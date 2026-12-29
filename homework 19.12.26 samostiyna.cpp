//19.12.26 samostiyna
//zavd1
using System;
using System.Collections.Generic;
using System.Linq;

namespace EmployeesApp
{
    class Employee
    {
        public int Id{ get; set; }
        public string FullName{ get; set; }
        public string Position{ get; set; }
        public decimal Salary{ get; set; }
        public string Email{ get; set; }

            public override string ToString()
        {
            return $"[{Id}] {FullName} | {Position} | {Salary} грн | {Email}";
        }
    }

    class EmployeeManager
    {
        private readonly List<Employee> _employees = new List<Employee>();
        private int _nextId = 1;

        public void Add(string fullName, string position, decimal salary, string email)
        {
            _employees.Add(new Employee
                {
                    Id = _nextId++,
                    FullName = fullName,
                    Position = position,
                    Salary = salary,
                    Email = email
                });
        }

        public bool RemoveById(int id)
        {
            var emp = _employees.FirstOrDefault(e = > e.Id == id);
            if (emp == null) return false;
            return _employees.Remove(emp);
        }

        public bool Update(int id, string fullName, string position, decimal salary, string email)
        {
            var emp = _employees.FirstOrDefault(e = > e.Id == id);
            if (emp == null) return false;

            emp.FullName = fullName;
            emp.Position = position;
            emp.Salary = salary;
            emp.Email = email;
            return true;
        }

        public List<Employee> Search(string namePart = null, string positionPart = null, decimal ? minSalary = null, decimal ? maxSalary = null)
        {
            return _employees.Where(e = >
                (string.IsNullOrWhiteSpace(namePart) || e.FullName.Contains(namePart, StringComparison.OrdinalIgnoreCase)) &&
                (string.IsNullOrWhiteSpace(positionPart) || e.Position.Contains(positionPart, StringComparison.OrdinalIgnoreCase)) &&
                (!minSalary.HasValue || e.Salary >= minSalary.Value) &&
                (!maxSalary.HasValue || e.Salary <= maxSalary.Value)
            ).ToList();
        }

        public List<Employee> SortBy(string field, bool descending = false)
        {
            IEnumerable<Employee> query = field.ToLower() switch
            {
                "name" = > descending ? _employees.OrderByDescending(e = > e.FullName) : _employees.OrderBy(e = > e.FullName),
                    "position" = > descending ? _employees.OrderByDescending(e = > e.Position) : _employees.OrderBy(e = > e.Position),
                    "salary" = > descending ? _employees.OrderByDescending(e = > e.Salary) : _employees.OrderBy(e = > e.Salary),
                    "email" = > descending ? _employees.OrderByDescending(e = > e.Email) : _employees.OrderBy(e = > e.Email),
                    _ = > _employees.OrderBy(e = > e.Id)
            };
            return query.ToList();
        }

        public List<Employee> GetAll() = > _employees.ToList();
    }

    class Program
    {
        static void Main()
        {
            Console.OutputEncoding = System.Text.Encoding.UTF8;
            var manager = new EmployeeManager();

            manager.Add("Іваненко Олег Петрович", "Junior .NET Dev", 28000, "o.ivanenko@company.ua");
            manager.Add("Ковальчук Марія Сергіївна", "QA Engineer", 34000, "m.kovalchuk@company.ua");
            manager.Add("Мельник Андрій Ігорович", "Team Lead", 75000, "a.melnyk@company.ua");

            Console.WriteLine("--- Усі співробітники ---");
            Print(manager.GetAll());

            manager.Update(1, "Іваненко Олег Петрович", "Middle .NET Dev", 45000, "o.ivanenko@company.ua");

            Console.WriteLine("\n--- Пошук (посада містить 'Dev', зарплата від 30000) ---");
            Print(manager.Search(positionPart: "Dev", minSalary : 30000));

            Console.WriteLine("\n--- Сортування за зарплатою (спадання) ---");
            Print(manager.SortBy("salary", descending: true));

            manager.RemoveById(2);
            Console.WriteLine("\n--- Після видалення ID 2 ---");
            Print(manager.GetAll());
        }

        static void Print(List<Employee> list)
        {
            if (list.Count == 0)
            {
                Console.WriteLine("Нічого не знайдено.");
                return;
            }
            foreach(var e in list) Console.WriteLine(e);
        }
    }
}
//zavd2
using System;
using System.Collections.Generic;
using System.Linq;

namespace CoursesApp
{
    class Student
    {
        public int Id{ get; set; }
        public string FullName{ get; set; }
        public string Group{ get; set; }

            public override bool Equals(object obj)
        {
            return obj is Student other && Id == other.Id;
        }

        public override int GetHashCode()
        {
            return Id.GetHashCode();
        }

        public override string ToString()
        {
            return $"[{Id}] {FullName} (група {Group})";
        }
    }

    class CourseProgress
    {
        public string CourseName{ get; set; }
        public double CurrentScore{ get; set; }
        public List<string> CompletedTopics{ get; set; } = new List<string>();
        public string CurrentTopic{ get; set; }

            public override string ToString()
        {
            string done = CompletedTopics.Count > 0 ? string.Join(", ", CompletedTopics) : "немає";
            return $"  • {CourseName}: {CurrentScore} балів | поточна: {CurrentTopic} | завершені: [{done}]";
        }
    }

    class CourseSystem
    {
        private readonly Dictionary<Student, List<CourseProgress>> _data = new Dictionary<Student, List<CourseProgress>>();

        public void AddOrUpdateStudent(int id, string fullName, string group)
        {
            var existing = _data.Keys.FirstOrDefault(s = > s.Id == id);
            if (existing != null)
            {
                existing.FullName = fullName;
                existing.Group = group;
            }
            else
            {
                _data[new Student{ Id = id, FullName = fullName, Group = group }] = new List<CourseProgress>();
            }
        }

        public bool AddOrUpdateCourseProgress(int studentId, string courseName, double score, string currentTopic, string newCompletedTopic = null)
        {
            var student = _data.Keys.FirstOrDefault(s = > s.Id == studentId);
            if (student == null) return false;

            var list = _data[student];
            var progress = list.FirstOrDefault(c = > c.CourseName.Equals(courseName, StringComparison.OrdinalIgnoreCase));

            if (progress == null)
            {
                progress = new CourseProgress
                {
                    CourseName = courseName,
                    CurrentScore = score,
                    CurrentTopic = currentTopic
                };
                if (!string.IsNullOrWhiteSpace(newCompletedTopic))
                    progress.CompletedTopics.Add(newCompletedTopic);

                list.Add(progress);
            }
            else
            {
                progress.CurrentScore = score;
                progress.CurrentTopic = currentTopic;
                if (!string.IsNullOrWhiteSpace(newCompletedTopic) && !progress.CompletedTopics.Contains(newCompletedTopic))
                    progress.CompletedTopics.Add(newCompletedTopic);
            }

            return true;
        }

        public List<KeyValuePair<Student, List<CourseProgress>>> Filter(
            string group = null,
            string courseName = null,
            string currentTopic = null,
            double ? minScore = null)
        {
            return _data.Where(pair = >
            {
                var student = pair.Key;
                var courses = pair.Value;

                if (!string.IsNullOrWhiteSpace(group) && !student.Group.Equals(group, StringComparison.OrdinalIgnoreCase))
                    return false;

                if (!string.IsNullOrWhiteSpace(courseName) || !string.IsNullOrWhiteSpace(currentTopic) || minScore.HasValue)
                {
                    return courses.Any(c = >
                        (string.IsNullOrWhiteSpace(courseName) || c.CourseName.Contains(courseName, StringComparison.OrdinalIgnoreCase)) &&
                        (string.IsNullOrWhiteSpace(currentTopic) || (c.CurrentTopic != null && c.CurrentTopic.Contains(currentTopic, StringComparison.OrdinalIgnoreCase))) &&
                        (!minScore.HasValue || c.CurrentScore >= minScore.Value)
                    );
                }

                return true;
            }).ToList();
        }

        public List<KeyValuePair<Student, List<CourseProgress>>> SortByAverageScore(bool descending = true)
        {
            double Avg(List<CourseProgress> c) = > c.Count == 0 ? 0 : c.Average(x = > x.CurrentScore);

            return descending
                ? _data.OrderByDescending(p = > Avg(p.Value)).ToList()
                : _data.OrderBy(p = > Avg(p.Value)).ToList();
        }

        public void PrintAll()
        {
            foreach(var pair in _data)
            {
                double avg = pair.Value.Count == 0 ? 0 : pair.Value.Average(c = > c.CurrentScore);
                Console.WriteLine($"{pair.Key} — сер. бал: {avg:F1}");
                foreach(var c in pair.Value)
                    Console.WriteLine(c);
            }
        }
    }

    class Program
    {
        static void Main()
        {
            Console.OutputEncoding = System.Text.Encoding.UTF8;
            var sys = new CourseSystem();

            sys.AddOrUpdateStudent(1, "Петренко Денис", "КН-31");
            sys.AddOrUpdateStudent(2, "Савченко Аліна", "КН-31");
            sys.AddOrUpdateStudent(3, "Ткаченко Максим", "ІПЗ-32");

            sys.AddOrUpdateCourseProgress(1, "C# OOP", 88, "Делегати та події", "Інтерфейси");
            sys.AddOrUpdateCourseProgress(1, "SQL", 76, "JOIN", "SELECT");
            sys.AddOrUpdateCourseProgress(2, "C# OOP", 95, "LINQ", "Колекції");
            sys.AddOrUpdateCourseProgress(3, "C# OOP", 64, "Класи", "Змінні");

            // Оновлення даних студента та прогресу
            sys.AddOrUpdateStudent(3, "Ткаченко Максим Олегович", "ІПЗ-32");
            sys.AddOrUpdateCourseProgress(3, "C# OOP", 72, "Наслідування", "Класи");

            Console.WriteLine("--- Рейтинг за успішністю ---");
            foreach(var pair in sys.SortByAverageScore())
            {
                double avg = pair.Value.Count == 0 ? 0 : pair.Value.Average(c = > c.CurrentScore);
                Console.WriteLine($"{pair.Key} — {avg:F1}");
            }

            Console.WriteLine("\n--- Фільтр: група КН-31, бал >= 85 ---");
            foreach(var pair in sys.Filter(group: "КН-31", minScore : 85))
            {
                Console.WriteLine(pair.Key);
                foreach(var c in pair.Value) Console.WriteLine(c);
            }
        }
    }
}
//20.12.26 samostiyna 
//zavd1 
using System;

namespace HomeworkDisposables
{
    class Play
    {
        public string Title{ get; set; }
        public string Author{ get; set; }
        public string Genre{ get; set; }
        public int Year{ get; set; }

            public Play(string title, string author, string genre, int year)
        {
            Title = title;
            Author = author;
            Genre = genre;
            Year = year;
        }

        public void PrintInfo()
        {
            Console.WriteLine($"П'єса: {Title} | Автор: {Author} | Жанр: {Genre} | Рік: {Year}");
        }

        // Деструктор (фіналізатор)
        ~Play()
        {
            Console.WriteLine($"[Деструктор] Видалено п'єсу: {Title}");
        }
    }

    class Program
    {
        static void Main()
        {
            Console.OutputEncoding = System.Text.Encoding.UTF8;

            Console.WriteLine("=== Завдання 1 ===");
            TestPlay();

            // Примусовий запуск GC для перевірки деструктора
            GC.Collect();
            GC.WaitForPendingFinalizers();

            Console.WriteLine("Кінець Main.");
        }

        static void TestPlay()
        {
            Play p1 = new Play("Лісова пісня", "Леся Українка", "Драма-феєрія", 1911);
            Play p2 = new Play("Кайдашева сім'я", "Іван Нечуй-Левицький", "Соціально-побутова повість", 1879);

            p1.PrintInfo();
            p2.PrintInfo();
        }
    }
}
//zavd2
using System;

namespace HomeworkDisposables
{
    enum ShopType
    {
        Grocery,   // Продовольчий
        Hardware,  // Господарський
        Clothing,  // Одяг
        Footwear   // Взуття
    }

    class Shop : IDisposable
    {
        private bool _disposed = false;

        public string Name{ get; set; }
        public string Address{ get; set; }
        public ShopType Type{ get; set; }

            public Shop(string name, string address, ShopType type)
        {
            Name = name;
            Address = address;
            Type = type;
        }

        public void PrintInfo()
        {
            Console.WriteLine($"Магазин: {Name} | Адреса: {Address} | Тип: {GetTypeUa()}");
        }

        private string GetTypeUa() = > Type switch
        {
            ShopType.Grocery = > "Продовольчий",
                ShopType.Hardware = > "Господарський",
                ShopType.Clothing = > "Одяг",
                ShopType.Footwear = > "Взуття",
                _ = > "Невідомо"
        };

        public void Dispose()
        {
            Dispose(true);
            GC.SuppressFinalize(this);
        }

        protected virtual void Dispose(bool disposing)
        {
            if (!_disposed)
            {
                if (disposing)
                {
                    Console.WriteLine($"[Dispose] Звільнено керовані ресурси магазину: {Name}");
                }
                _disposed = true;
            }
        }
    }

    class Program
    {
        static void Main()
        {
            Console.OutputEncoding = System.Text.Encoding.UTF8;

            Console.WriteLine("=== Завдання 2 ===");
            Shop shop = new Shop("АТБ", "вул. Шевченка, 10", ShopType.Grocery);
            shop.PrintInfo();

            // Явний виклик Dispose
            shop.Dispose();
        }
    }
}
//zavd3
using System;

namespace HomeworkTask3
{
    enum ShopType
    {
        Grocery,   // Продовольчий
        Hardware,  // Господарський
        Clothing,  // Одяг
        Footwear   // Взуття
    }

    class Play : IDisposable
    {
        private bool _disposed = false;

        public string Title{ get; set; }
        public string Author{ get; set; }
        public string Genre{ get; set; }
        public int Year{ get; set; }

            public Play(string title, string author, string genre, int year)
        {
            Title = title;
            Author = author;
            Genre = genre;
            Year = year;
        }

        public void PrintInfo()
        {
            Console.WriteLine($"П'єса: {Title} | Автор: {Author} | Жанр: {Genre} | Рік: {Year}");
        }

        public void Dispose()
        {
            Dispose(true);
            GC.SuppressFinalize(this);
        }

        protected virtual void Dispose(bool disposing)
        {
            if (!_disposed)
            {
                if (disposing)
                {
                    Console.WriteLine($"[Play.Dispose] Звільнено ресурси: {Title}");
                }
                _disposed = true;
            }
        }

        ~Play()
        {
            Dispose(false);
            Console.WriteLine($"[~Play] Фіналізатор викликано для: {Title}");
        }
    }

    class Shop : IDisposable
    {
        private bool _disposed = false;

        public string Name{ get; set; }
        public string Address{ get; set; }
        public ShopType Type{ get; set; }

            public Shop(string name, string address, ShopType type)
        {
            Name = name;
            Address = address;
            Type = type;
        }

        public void PrintInfo()
        {
            Console.WriteLine($"Магазин: {Name} | Адреса: {Address} | Тип: {Type}");
        }

        public void Dispose()
        {
            Dispose(true);
            GC.SuppressFinalize(this);
        }

        protected virtual void Dispose(bool disposing)
        {
            if (!_disposed)
            {
                if (disposing)
                {
                    Console.WriteLine($"[Shop.Dispose] Звільнено ресурси: {Name}");
                }
                _disposed = true;
            }
        }

        ~Shop()
        {
            Dispose(false);
            Console.WriteLine($"[~Shop] Фіналізатор викликано для: {Name}");
        }
    }

    class Program
    {
        static void Main()
        {
            Console.OutputEncoding = System.Text.Encoding.UTF8;

            Console.WriteLine("=== Тест using (Dispose) ===");
            using (var play = new Play("Тіні забутих предків", "Михайло Коцюбинський", "Повість/Драма", 1911))
            {
                play.PrintInfo();
            }

            using (var shop = new Shop("Intertop", "пр. Свободи, 5", ShopType.Footwear))
            {
                shop.PrintInfo();
            }

            Console.WriteLine("\n=== Тест фіналізаторів (об'єкти без Dispose) ===");
            CreateWithoutDispose();

            GC.Collect();
            GC.WaitForPendingFinalizers();

            Console.WriteLine("Завершення програми.");
        }

        static void CreateWithoutDispose()
        {
            _ = new Play("Наталка Полтавка", "Іван Котляревський", "Оперета", 1819);
            _ = new Shop("Епіцентр", "вул. Садова, 22", ShopType.Hardware);
        }
    }
}
//20.12.26 practicka
//zavd1
using System;

namespace Module10GC
{
    class Film
    {
        public string Title{ get; set; }
        public string Studio{ get; set; }
        public string Genre{ get; set; }
        public int DurationMinutes{ get; set; }
        public int Year{ get; set; }

            public Film(string title, string studio, string genre, int durationMinutes, int year)
        {
            Title = title;
            Studio = studio;
            Genre = genre;
            DurationMinutes = durationMinutes;
            Year = year;
        }

        public void PrintInfo()
        {
            Console.WriteLine($"Фільм: {Title} | Студія: {Studio} | Жанр: {Genre} | Тривалість: {DurationMinutes} хв | Рік: {Year}");
        }

        // Деструктор (фіналізатор)
        ~Film()
        {
            Console.WriteLine($"[Деструктор] Видалено фільм: {Title}");
        }
    }

    class Program
    {
        static void Main()
        {
            Console.OutputEncoding = System.Text.Encoding.UTF8;

            Console.WriteLine("=== Завдання 1 ===");
            TestFilm();

            // Примусовий запуск GC для перевірки деструктора
            GC.Collect();
            GC.WaitForPendingFinalizers();

            Console.WriteLine("Кінець Main.");
        }

        static void TestFilm()
        {
            Film f1 = new Film("Інтерстеллар", "Paramount Pictures", "Фантастика", 169, 2014);
            Film f2 = new Film("Матриця", "Warner Bros.", "Бойовик / Фантастика", 136, 1999);

            f1.PrintInfo();
            f2.PrintInfo();
        }
    }
}
//zavd2
using System;
using System.Collections.Generic;

namespace Module10GC
{
    class Performance : IDisposable
    {
        private bool _disposed = false;

        public string Title{ get; set; }
        public string Theater{ get; set; }
        public string Genre{ get; set; }
        public int DurationMinutes{ get; set; }
        public List<string> Actors{ get; set; }

            public Performance(string title, string theater, string genre, int durationMinutes, List<string> actors)
        {
            Title = title;
            Theater = theater;
            Genre = genre;
            DurationMinutes = durationMinutes;
            Actors = actors;
        }

        public void PrintInfo()
        {
            string actorsList = string.Join(", ", Actors);
            Console.WriteLine($"Вистава: {Title} | Театр: {Theater} | Жанр: {Genre} | Тривалість: {DurationMinutes} хв");
            Console.WriteLine($"Актори: {actorsList}");
        }

        public void Dispose()
        {
            Dispose(true);
            GC.SuppressFinalize(this);
        }

        protected virtual void Dispose(bool disposing)
        {
            if (!_disposed)
            {
                if (disposing)
                {
                    Actors ? .Clear();
                    Console.WriteLine($"[Dispose] Звільнено керовані ресурси вистави: {Title}");
                }
                _disposed = true;
            }
        }
    }

    class Program
    {
        static void Main()
        {
            Console.OutputEncoding = System.Text.Encoding.UTF8;

            Console.WriteLine("=== Завдання 2 ===");
            Performance perf = new Performance(
                "Кайдашева сім'я",
                "Театр ім. Івана Франка",
                "Комедія",
                140,
                new List<string>{ "Наталія Сумська", "Анатолій Хостікоєв", "Остап Ступка" }
            );

            perf.PrintInfo();

            // Явний виклик Dispose
            perf.Dispose();
        }
    }
}
//zavd3
using System;
using System.Collections.Generic;

namespace Module10Task3
{
    class Film : IDisposable
    {
        private bool _disposed = false;

        public string Title{ get; set; }
        public string Studio{ get; set; }
        public string Genre{ get; set; }
        public int DurationMinutes{ get; set; }
        public int Year{ get; set; }

            public Film(string title, string studio, string genre, int durationMinutes, int year)
        {
            Title = title;
            Studio = studio;
            Genre = genre;
            DurationMinutes = durationMinutes;
            Year = year;
        }

        public void PrintInfo()
        {
            Console.WriteLine($"Фільм: {Title} | Студія: {Studio} | Жанр: {Genre} | Тривалість: {DurationMinutes} хв | Рік: {Year}");
        }

        public void Dispose()
        {
            Dispose(true);
            GC.SuppressFinalize(this);
        }

        protected virtual void Dispose(bool disposing)
        {
            if (!_disposed)
            {
                if (disposing)
                {
                    Console.WriteLine($"[Film.Dispose] Звільнено ресурси: {Title}");
                }
                _disposed = true;
            }
        }

        ~Film()
        {
            Dispose(false);
            Console.WriteLine($"[~Film] Фіналізатор викликано для: {Title}");
        }
    }

    class Performance : IDisposable
    {
        private bool _disposed = false;

        public string Title{ get; set; }
        public string Theater{ get; set; }
        public string Genre{ get; set; }
        public int DurationMinutes{ get; set; }
        public List<string> Actors{ get; set; }

            public Performance(string title, string theater, string genre, int durationMinutes, List<string> actors)
        {
            Title = title;
            Theater = theater;
            Genre = genre;
            DurationMinutes = durationMinutes;
            Actors = actors;
        }

        public void PrintInfo()
        {
            Console.WriteLine($"Вистава: {Title} | Театр: {Theater} | Жанр: {Genre} | Тривалість: {DurationMinutes} хв");
            Console.WriteLine($"Актори: {string.Join(", ", Actors)}");
        }

        public void Dispose()
        {
            Dispose(true);
            GC.SuppressFinalize(this);
        }

        protected virtual void Dispose(bool disposing)
        {
            if (!_disposed)
            {
                if (disposing)
                {
                    Actors ? .Clear();
                    Console.WriteLine($"[Performance.Dispose] Звільнено ресурси: {Title}");
                }
                _disposed = true;
            }
        }

        ~Performance()
        {
            Dispose(false);
            Console.WriteLine($"[~Performance] Фіналізатор викликано для: {Title}");
        }
    }

    class Program
    {
        static void Main()
        {
            Console.OutputEncoding = System.Text.Encoding.UTF8;

            Console.WriteLine("=== Тест using (Dispose) ===");
            using (var film = new Film("Початок", "Warner Bros.", "Трилер", 148, 2010))
            {
                film.PrintInfo();
            }

            using (var perf = new Performance(
                "Гамлет",
                "Молодий театр",
                "Трагедія",
                160,
                new List<string>{ "Актор 1", "Актор 2" }))
            {
                perf.PrintInfo();
            }

            Console.WriteLine("\n=== Тест фіналізаторів (без Dispose) ===");
            CreateWithoutDispose();

            GC.Collect();
            GC.WaitForPendingFinalizers();

            Console.WriteLine("Завершення програми.");
        }

        static void CreateWithoutDispose()
        {
            _ = new Film("Дюна", "Legendary", "Фантастика", 155, 2021);
            _ = new Performance(
                "Лісова пісня",
                "Театр драми і комедії",
                "Драма-феєрія",
                120,
                new List<string>{ "Актор А", "Актор Б" });
        }
    }
}
