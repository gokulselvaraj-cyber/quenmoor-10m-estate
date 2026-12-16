// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore exclusion inputs as supplied by the quoting front ends.
struct AmerOffshoreExclusionInput {
    std::string exclusion_no{};
    std::string offshore_ref{};
    std::string port_of_loading{};
    std::string effective_date{};
    std::string cargo_class{};
    std::string insured_name{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string vessel_name{};
    std::string broker_ref{};
    double gross_amount{};
    std::string voyage_ref{};
    double deductible_amount{};
    std::string created_ts{};
};

/// AmerOffshoreExclusionRater archives amer offshore exclusion when the vessel changes flag.
class AmerOffshoreExclusionRater {
public:
    explicit AmerOffshoreExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreExclusionInput& in) const;
    double rateReserveByClass(const AmerOffshoreExclusionInput& in) const;
    double rateSurchargeForTerm(const AmerOffshoreExclusionInput& in) const;
    double rateDiscountForPeril(const AmerOffshoreExclusionInput& in) const;
    double rateLevyByAge(const AmerOffshoreExclusionInput& in) const;
    double rateExcessForPeril(const AmerOffshoreExclusionInput& in) const;
    double rateDiscountByClass(const AmerOffshoreExclusionInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
