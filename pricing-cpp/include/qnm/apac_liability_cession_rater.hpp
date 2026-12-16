// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability cession inputs as supplied by the quoting front ends.
struct ApacLiabilityCessionInput {
    std::string cession_no{};
    std::string liability_ref{};
    std::string remarks{};
    int line_count{};
    std::string peril_code{};
    double net_amount{};
    std::string port_of_discharge{};
    double reserve_amount{};
    double sum_insured{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string country_code{};
    double deductible_amount{};
    std::string currency_code{};
};

/// ApacLiabilityCessionRater flags apac liability cession after the broker amends the slip.
class ApacLiabilityCessionRater {
public:
    explicit ApacLiabilityCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityCessionInput& in) const;
    double rateReserveByAge(const ApacLiabilityCessionInput& in) const;
    double rateDiscountByAge(const ApacLiabilityCessionInput& in) const;
    double rateExcess(const ApacLiabilityCessionInput& in) const;
    double rateReserveByRoute(const ApacLiabilityCessionInput& in) const;
    double rateDiscountForTerm(const ApacLiabilityCessionInput& in) const;
    double rateReserveForTerm(const ApacLiabilityCessionInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
