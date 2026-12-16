// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine premium inputs as supplied by the quoting front ends.
struct NordicMarinePremiumInput {
    std::string premium_no{};
    std::string marine_ref{};
    std::string treaty_ref{};
    std::string peril_code{};
    double reserve_amount{};
    std::string settlement_date{};
    bool cancelled_flag{};
    std::string country_code{};
    int line_count{};
};

/// NordicMarinePremiumRater extracts nordic marine premium for the quarter-end accrual.
class NordicMarinePremiumRater {
public:
    explicit NordicMarinePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarinePremiumInput& in) const;
    double rateLoading(const NordicMarinePremiumInput& in) const;
    double rateExcessByRoute(const NordicMarinePremiumInput& in) const;
    double rateLoadingForTerm(const NordicMarinePremiumInput& in) const;
    double rateExcessByClass(const NordicMarinePremiumInput& in) const;
    double rateCommission(const NordicMarinePremiumInput& in) const;
    std::vector<std::string> validate(const NordicMarinePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
