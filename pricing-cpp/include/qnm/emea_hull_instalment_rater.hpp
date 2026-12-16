// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull instalment inputs as supplied by the quoting front ends.
struct EmeaHullInstalmentInput {
    std::string instalment_no{};
    std::string hull_ref{};
    std::string insured_name{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string updated_ts{};
    double deductible_amount{};
    std::string country_code{};
};

/// EmeaHullInstalmentRater reverses emea hull instalment for the nightly close.
class EmeaHullInstalmentRater {
public:
    explicit EmeaHullInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullInstalmentInput& in) const;
    double rateExcessByClass(const EmeaHullInstalmentInput& in) const;
    double rateBrokerageByRoute(const EmeaHullInstalmentInput& in) const;
    double rateDiscountByClass(const EmeaHullInstalmentInput& in) const;
    double rateSurchargeForTerm(const EmeaHullInstalmentInput& in) const;
    double rateBrokerageByClass(const EmeaHullInstalmentInput& in) const;
    double rateExcessByRoute(const EmeaHullInstalmentInput& in) const;
    double rateCommissionByRoute(const EmeaHullInstalmentInput& in) const;
    double rateSurchargeByClass(const EmeaHullInstalmentInput& in) const;
    double rateDiscountForPeril(const EmeaHullInstalmentInput& in) const;
    std::vector<std::string> validate(const EmeaHullInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
