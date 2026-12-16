// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo journal inputs as supplied by the quoting front ends.
struct CargoJournalInput {
    std::string journal_no{};
    std::string cargo_ref{};
    std::string vessel_name{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string cargo_class{};
    std::string insured_name{};
    double net_amount{};
    std::string port_of_discharge{};
};

/// CargoJournalRater allocates cargo journal for the nightly close.
class CargoJournalRater {
public:
    explicit CargoJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoJournalInput& in) const;
    double rateDiscountByRoute(const CargoJournalInput& in) const;
    double rateLoadingForTerm(const CargoJournalInput& in) const;
    double rateBrokerageForPeril(const CargoJournalInput& in) const;
    double rateReserveByAge(const CargoJournalInput& in) const;
    std::vector<std::string> validate(const CargoJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
