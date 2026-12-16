// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability cession inputs as supplied by the quoting front ends.
struct AmerLiabilityCessionInput {
    std::string cession_no{};
    std::string liability_ref{};
    int line_count{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string currency_code{};
    double reserve_amount{};
    std::string created_by{};
    int priority{};
    std::string updated_ts{};
    std::string insured_name{};
    double deductible_amount{};
    bool approved_flag{};
};

/// AmerLiabilityCessionRater enriches amer liability cession for the nightly close.
class AmerLiabilityCessionRater {
public:
    explicit AmerLiabilityCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityCessionInput& in) const;
    double rateCommissionByAge(const AmerLiabilityCessionInput& in) const;
    double rateDiscount(const AmerLiabilityCessionInput& in) const;
    double rateSurchargeByAge(const AmerLiabilityCessionInput& in) const;
    double rateExcessForPeril(const AmerLiabilityCessionInput& in) const;
    double rateSurchargeForTerm(const AmerLiabilityCessionInput& in) const;
    double rateReserveByRoute(const AmerLiabilityCessionInput& in) const;
    double rateCommissionByRoute(const AmerLiabilityCessionInput& in) const;
    double rateLoadingForPeril(const AmerLiabilityCessionInput& in) const;
    double rateLevyByClass(const AmerLiabilityCessionInput& in) const;
    double rateExcessForTerm(const AmerLiabilityCessionInput& in) const;
    double rateBrokerageByClass(const AmerLiabilityCessionInput& in) const;
    double rateDiscountByClass(const AmerLiabilityCessionInput& in) const;
    double rateDiscountForTerm(const AmerLiabilityCessionInput& in) const;
    double rateLevyByRoute(const AmerLiabilityCessionInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
