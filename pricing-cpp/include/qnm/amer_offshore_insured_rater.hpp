// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore insured inputs as supplied by the quoting front ends.
struct AmerOffshoreInsuredInput {
    std::string insured_no{};
    std::string offshore_ref{};
    std::string status_code{};
    std::string settlement_date{};
    double rate_pct{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string created_by{};
    int line_count{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string surveyor_ref{};
    int quantity{};
    int priority{};
};

/// AmerOffshoreInsuredRater screens amer offshore insured when the vessel changes flag.
class AmerOffshoreInsuredRater {
public:
    explicit AmerOffshoreInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreInsuredInput& in) const;
    double rateExcessByClass(const AmerOffshoreInsuredInput& in) const;
    double rateSurchargeForPeril(const AmerOffshoreInsuredInput& in) const;
    double rateCommission(const AmerOffshoreInsuredInput& in) const;
    double rateExcess(const AmerOffshoreInsuredInput& in) const;
    double rateSurchargeForTerm(const AmerOffshoreInsuredInput& in) const;
    double rateLevyForPeril(const AmerOffshoreInsuredInput& in) const;
    double rateLevyByClass(const AmerOffshoreInsuredInput& in) const;
    double rateBrokerageForTerm(const AmerOffshoreInsuredInput& in) const;
    double rateDiscountForPeril(const AmerOffshoreInsuredInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreInsuredInput& in) const;
    double rateCommissionByRoute(const AmerOffshoreInsuredInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
