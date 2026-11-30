#include <iostream>
#include "ip_filter.h"


// ("",  '.') -> [""]
// ("11", '.') -> ["11"]
// ("..", '.') -> ["", "", ""]
// ("11.", '.') -> ["11", ""]
// (".11", '.') -> ["", "11"]
// ("11.22", '.') -> ["11", "22"]



int main()
{
    try
    {
        std::vector<Ip> ip_pool;

        for(std::string line; std::getline(std::cin, line);)
        {
            if (line.empty()) continue;
            ip_pool.push_back(parse_ip(split(line, '\t').at(0)));
        }

        std::sort(ip_pool.begin(), ip_pool.end(), std::greater<>{});
        for (const auto& [a, b, c, d] : ip_pool){
            std::cout << a << '.' << b << '.' << c << '.' << d << '\n';
        }

        constexpr Ip target = generate_ip(1356);
        static_assert(std::get<0>(target) >= 0);

       print_ip(target);

        if (std::find(ip_pool.begin(), ip_pool.end(), target) != ip_pool.end()){
            std::cout << "Target IP was found in IP pool\n";
        }else{
            std::cout << "Target IP wasn't found in IP pool\n";
        }

        int first = 1;
        auto first_is_1 = [first](const Ip& ip) {
            return std::get<0>(ip) == first;
        };

        auto is_46_70 = [](const Ip& ip) {
            return std::get<0>(ip) == 46 && std::get<1>(ip) == 70;
        };

        auto any_46 = [](const Ip& ip) {
            const auto& [a, b, c, d] = ip;
            return a == 46 || b == 46 || c == 46 || d == 46;
        };

        print_if(ip_pool, first_is_1);
        print_if(ip_pool, is_46_70);
        print_if(ip_pool, any_46);

        // 222.173.235.246
        // 222.130.177.64
        // 222.82.198.61
        // ...
        // 1.70.44.170
        // 1.29.168.152
        // 1.1.234.8

        // TODO filter by first byte and output
        // ip = filter(1)

        // 1.231.69.33
        // 1.87.203.225
        // 1.70.44.170
        // 1.29.168.152
        // 1.1.234.8

        // TODO filter by first and second bytes and output
        // ip = filter(46, 70)

        // 46.70.225.39
        // 46.70.147.26
        // 46.70.113.73
        // 46.70.29.76

        // TODO filter by any byte and output
        // ip = filter_any(46)

        // 186.204.34.46
        // 186.46.222.194
        // 185.46.87.231
        // 185.46.86.132
        // 185.46.86.131
        // 185.46.86.131
        // 185.46.86.22
        // 185.46.85.204
        // 185.46.85.78
        // 68.46.218.208
        // 46.251.197.23
        // 46.223.254.56
        // 46.223.254.56
        // 46.182.19.219
        // 46.161.63.66
        // 46.161.61.51
        // 46.161.60.92
        // 46.161.60.35
        // 46.161.58.202
        // 46.161.56.241
        // 46.161.56.203
        // 46.161.56.174
        // 46.161.56.106
        // 46.161.56.106
        // 46.101.163.119
        // 46.101.127.145
        // 46.70.225.39
        // 46.70.147.26
        // 46.70.113.73
        // 46.70.29.76
        // 46.55.46.98
        // 46.49.43.85
        // 39.46.86.85
        // 5.189.203.46
    }
    catch(const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}
