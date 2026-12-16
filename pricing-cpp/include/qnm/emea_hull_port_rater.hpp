// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull port inputs as supplied by the quoting front ends.
struct EmeaHullPortInput {
    std::string port_no{};
    std::string hull_ref{};
    double reserve_amount{};
    int container_count{};
    double gross_amount{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string currency_code{};
    double deductible_amount{};
    std::string country_code{};
    std::string cargo_class{};
};

/// EmeaHullPortRater posts emea hull port when the surveyor report arrives.
class EmeaHullPortRater {
public:
    explicit EmeaHullPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullPortInput& in) const;
    double rateBrokerageForTerm(const EmeaHullPortInput& in) const;
    double rateDiscountByRoute(const EmeaHullPortInput& in) const;
    double rateDiscount(const EmeaHullPortInput& in) const;
    double rateCommissionForTerm(const EmeaHullPortInput& in) const;
    double rateSurchargeForTerm(const EmeaHullPortInput& in) const;
    double rateReserveByAge(const EmeaHullPortInput& in) const;
    double rateReserve(const EmeaHullPortInput& in) const;
    std::vector<std::string> validate(const EmeaHullPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
