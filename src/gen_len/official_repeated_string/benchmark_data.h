#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <iostream>

struct RawData_Product {
    std::vector<std::string> f1;
    std::vector<std::string> f2;
    std::vector<std::string> f3;
    std::vector<std::string> f4;
    std::vector<std::string> f5;
    std::vector<std::string> f6;
    std::vector<std::string> f7;
    std::vector<std::string> f8;
    std::vector<std::string> f9;
    std::vector<std::string> f10;
};

inline RawData_Product prepare_benchmark_data() {
    RawData_Product data;

    // Repeated f1 (1 items)
    data.f1.push_back("eZ2ypR1PjCCU5tWUJkYmL3BKagDmZDlZS8wQLMn2iAE5qZcnweYagr9QqDZtxEaGbPrfvz8KmtrN7ymlhmZB1R9mM7hzXi7HvwrDFn23rEIMSBQ4lbkGdrAjx0qKaWW3xqMykA6veD0RXWrtE7xLCeAdrwNd2NzlaSJDhH4DHBrBcpxShNsi3u6lLf821n7ee");

    // Repeated f2 (4 items)
    data.f2.push_back("uRNmAk8BzFxyy5q68xL0KctUrvHhrZ7dgcMRc6rzbyZoPU0wiH0OFULnbrKSOit6e528Fxxrjxl");
    data.f2.push_back("EvFFqi2LpCsf95SDF8JnAiintfjN3WSSyZs8EcdHIIibt9dKCSm7JBrKjIhLLeWfNZyC2YPHK8n3fseDGWFTEtLtIrwiH56Dkk6cDHRPNrwCGwQjRAOrG8Cn5aZtGp5JjNe63fpBlZDHQttnZWBiWwLtR1sHRk5m2zHWcRzdbHYAnlfEW6iS8jlIuVW");
    data.f2.push_back("Dqknt4jyCkIMspudbBLqkoX");
    data.f2.push_back("uaKVhorzJJ1NksJLwtdgbkAxBmVWSS6xXdDY0zr1T5Qpid80VCLMIvpVXvzSbv4HSQCKhsBgYI9Y5mesVeA4wSyn0RQ1LTSdQbFOPtAo37QLbUiWP9cIjOvLJ8fgGOmiAthFCVrA73JPTFwVaaPGFUxDnFxjjqfD9HvFdYl8KqwS9jvRIydwZcazcZrZ2AO9gqSYaadAKdwSbEnAuMfuDZ5N9lJbT5jCHLVhNjLlOOES4ZyY8NSyfhnjI8wLvpH4GuOemcl3");

    // Repeated f3 (4 items)
    data.f3.push_back("jANxh35Kzi6efHQgZxK5q9pFG8vQM78s2pI0IP4Em9UPw3oKA9mEFnVDdx5SkamGd3YXl8qDCwWZuUYNw4dCdgsjULtZrrIIsTJTTmjPf0fDvJZuZ8Tg949ShC2yF3nnu1Tp5mmRmuswE3O1wY2iaef3Lh1aK6bR0q0DOPpUqfBIuDBIrlVfx5YhyMYP440NOZ35oL9s");
    data.f3.push_back("64aYRXPEit4Q19GJjdGNfZr4hgfb9q9UIEz2YYd9ewX4a0AFg73bsb4p4iV4q4qBubPbmPfOIgOHZLKlMTOeZox8Rh95Y2Y4Tc4bXQ27b4RU9KimJzye268RQvBKefC3EGpP3NsoDfvStptEt9EVnwyVxIMDZiSvk4kp5TwRJl4PWWyFn2gOwIzq0NpMoSkZEBgTabk3AkbN4LNnTMzp3j2wmTRLQ9cw3JA35pYJuQzQ60qPSvCUG3RjAdGg9lBEE0JMrkSwWHMNr7odsjlxsZIjzDXFoP54Lowu");
    data.f3.push_back("bBddHILw8ZLiJGWQeC85tZ5vj48yjFmURH29bdy7SFbAszDer0bRynNie4T81oscugwf2KMp782JTZr7UVTy7NQ5Wz0rvl6fmAlS9B9H4xMl0HYg8gxpY65o2B4FyxAHr");
    data.f3.push_back("z8vELOJTTxnkKyWcKwbU2v9drCUUuM7lJHyDO7pDWxb8OgElZIFAPxvyyifeIFRn3iHdBSTVF9mZySlnhunkYFSpa3TOPhLktnkvmwiLT1XSOBUcx4JI5GOCAE2pV1hfmU5tYEm7suEGHZBwiETAgLZHDFTdCGCMFw3m9MLvHrCO68Jv7Yz7SNP5AlYvD1578MilAiOjdvSmwbj6Isj7H6jIjv21HkPcg8V2Y4vUwPHotPVz8YRXosjnwbFX5nDsOaK3hc8cJ8r9jrGnfqEDSmMViiipT6Q");

    // Repeated f4 (2 items)
    data.f4.push_back("Nfr3VSaTqC1sWl1WoqvibBWQikCdLUuRZ4WmPEnuUE7WB9dkSlTuMN4oLXr4rLbgghTh1L4OKzt8J39DhvkP2aq69vEAFVsvyleLmUgv5uJk386vbuNZWh15W5fdYSLMy4BdyguYefWL0QIBN6O572llOlUuoW1vHwMnlxwDPmERLYbjpp6CZ1n5CSrvyCm3pZNCjtqzGyLYMlPPkQMB2GKvJndsqzSxf29T0fI62OhEjXoglaWLube8wplQ9idYqjbahs2fyqZvZ");
    data.f4.push_back("Nzp2VvH8111T3mJG1aqKcoiWPJsk6D4IvhvF");

    // Repeated f5 (2 items)
    data.f5.push_back("zTjtj9cuPcrw0narVatjLU9sJyCxG9MJQhbPpNJRQBHyHyikCvDmC7NLh90wTMhBErIMpuBpW9sLByP1rUZfNs1ugUiZsraDvimatJl5m0OWHR6e6AWOlJMpIp2CLiYHfK7k3UjlYedCBoNmnYhKUTMN643rC8Ung0IkS30SphPGga7cMZUOw4y4XhNukotXCfasdSqZOLzfFFx5aAVwK");
    data.f5.push_back("PEAqYXppmkjCnUIOvkRR3tirLH0XkAYCQ7t");

    // Repeated f6 (3 items)
    data.f6.push_back("2P4KenJdLqvWUhtfO8P5L6YhHkDfUlV8T36QID9O82TrFVsENooOcw617jyiEp3F0fRO1qjK1WFAEejJ1E1GnJVHtJkYWgMbG86Cd9csASUlzNSJrkIMwI");
    data.f6.push_back("MjfbVIjMxjeAVp3NaGE5AljMWakQuKbi6wk1GBti4sZv5W9iqDs34LfBwgApfmL1avEl7SJOtY1PPHtX1nTB8bB3ixrq7fmrYk3ou6M");
    data.f6.push_back("tXnm3sIJtgv50Pxk2dYiSZS");

    // Repeated f7 (5 items)
    data.f7.push_back("4cFkEcHxmYmWCbjtzqBCa6n2rZD3rQLk5kqbx9oO9okVsEZnxXmqO3Z2pKaiasnUnwmoCpc405zLcIi197kBctq8slemNsMYtoKKNv");
    data.f7.push_back("zHUFqzvpbHS9g3Fo5tlxYIBdh5wVJ2xGVPSAkd1S8dTcV69rVRygZOjzvhjRHWOU7ZBFEB5d2qsDbJU3nPhYNAhxwrvY4NlJguG9nigZqnMrKocAUrToB4WkLxmw0EIagRVoeJaSCd1MtnbCZXXuFI8tBmmy6avhS");
    data.f7.push_back("dqg4myleQt3xp6db2ESIfRN9cxNFzu2dd1DEUaiJ8vi9a5VumO1TLcJeLNDsx4tltkWmXujthe1vj7MdPMmmCJxPCXV9oLkRfM7oQBF83hrTtz6xXNqpZLGAqaOk24X3GTO1T8hpC1KXxQtiA77HkqNr");
    data.f7.push_back("e6IziMyWk9Cm49JbcO7tCQZFyFMk3wpiHbfNJrXrSGze5ccegTBW1d6gUPeyMMIzwBU6VVhKt9ofBAkE2RB2rnFXhkouOxrxc");
    data.f7.push_back("U881bNGPvbYLZFEnRBGDS8LjpqRkdHO1DG58wxrOlg7HYdDRpQONezxcHAuNqZBlh0AFRt8RjmOggDuu3vZBEaHk7D6lRsrMo61zAiJNzhfp5osaMf8w7TeOJzRZcUGmfxeX5xZxzydyL2GRp4vhFnpT0SXTwV9o1wH5k");

    // Repeated f8 (4 items)
    data.f8.push_back("K00rU0aGQHwFvPLmWpKExj4cpoyjUkdhAoaXU9AA7gqwC6jwwciVj9PdlEVLtZy16Y7i6Apd7cd7saiuSOYvIDrq5prNbcqB71cHQWqrG8ureNgvW08RzrlBCqoqW37w4H7J5W3aDcxldE9j12P8WY8XiqAgrxkYsfXKhCmSqpLcOvb62JCYqZ3RPkwtVUtIagOFce86DtY5A2a1EXFOtBVBA38NVIT2wG5jOcgzQomKn6YD6VLEvEQS0GcM");
    data.f8.push_back("qxU7IS5kzeR4nwvSZypNQkcOpqakwoQQWOTPlABhhX8bxmqgIDfc22wp6hdRGc6pr8mCnJlpiGCNIEsRy61xMZ4S0sljXPaUN9");
    data.f8.push_back("rWoiu9iuT7J7jsksRMP8fGVRYc4MaH4cjNHxz2fDxWaWyTtah3Szrpf0XKquJzAn7TDuGvWFAOatDnDpQNoqDj4JwfgDpQ8kergjISJRCIqNTMppGuVvkqlEFZO24boM7RWlBFLZdBGHbNn3CbF8MDaHoeiMiaTFOKowxP1nvD0eyiX7tAhXQFKJgiO29qoBBkPwtnvQyKJF9hp9UmLu7W9xafZptUFQ3dLipHqM5xOqFnHc6XpBx4");
    data.f8.push_back("JxGqGdrQyEG8mrf0jaPtyRDC22Vr0Q3ZCSEqqJNJjhCf1xllWkOQSMZDjUNJkz8te6qfoYL5xFms9bSq0bBu5RTn9VH9WOdFa6cEHOlbf12OiGpRcD2DpVgDQmPEAKtll6UjaEGM6zbx3DSKtZCDTD4m7uLVwC1ft7MDyiJOVb7iGIsHNnlx8zNo7ydmchElcnV0ZG6KR4PbTaj4PGUqs5EGPnLm0MC8JezsldMuY399b1YcDwC6z1uSglom1JcySCN2xDsw1wBS4XG");

    // Repeated f9 (2 items)
    data.f9.push_back("x5SiXgU62ZK");
    data.f9.push_back("lCNEVMRbtDFYNLyxBINdGS2NL91mDAdUIEH5PoJI3yzyfZqkkJviB16MJlRhDpJ0Ffa18nnnI8beP2k8ZGkvW89E3hHcxKsC051E3vfN1rbHHuLZOz8zAx0T8");

    // Repeated f10 (3 items)
    data.f10.push_back("GGOzBzuj3ZUbgYExJ2Rnz906swNrVkegyLVwazXMHuR2P8pifQql3tbvUcBvKXZpa6dDx7qPUGAjgNoU6f7nGK8d9RnoFtGUtoGXu31GlTscvheEjZWMmEaptLgDRIsynUDFalpC8qvHo4UurI8tTKVXBVnZqvVccwlNw5DZQMLAa9qTO8xi2OzrmVUJeAebNsqfuqcNxaR29kFGW4uBgsjMvqej7QwFE0KCB");
    data.f10.push_back("ne27iIGLIajC6kGmvlJJ1JRtyetGiCWi9zguM9Z2ctfhvleXAcu09ZujSkMAcZjMjLLqnvQQCJFlCOceBhnbmKPJN7fSvnEo2XphRnKYrJrMefAersys");
    data.f10.push_back("wrwJKLzbV1BRAb7wOB9rosqM0i8bcHHzIyPWPetNJEx7nlZHxtTk4zIwC40hamz3ke6R1gGPBjLHaeKWkuwc6x8zoIDiwLF23IkW0BQJJXGVhe5u2operm40KJVZMjwsAROhSGMoBM0wGPxJgJXsOGhGXRNRtPTs3YejbiFklmIFSUeYWz");


    return data;
}