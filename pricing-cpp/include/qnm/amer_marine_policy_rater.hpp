// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine policy inputs as supplied by the quoting front ends.
struct AmerMarinePolicyInput {
    std::string policy_no{};
    std::string marine_ref{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string treaty_ref{};
    std::string settlement_date{};
};

/// AmerMarinePolicyRater flags amer marine policy when the vessel changes flag.
class AmerMarinePolicyRater {
public:
    explicit AmerMarinePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarinePolicyInput& in) const;
    double rateLevyByClass(const AmerMarinePolicyInput& in) const;
    double rateReserveForPeril(const AmerMarinePolicyInput& in) const;
    double rateCommissionByClass(const AmerMarinePolicyInput& in) const;
    double rateLoadingForTerm(const AmerMarinePolicyInput& in) const;
    double rateReserveByAge(const AmerMarinePolicyInput& in) const;
    double rateBrokerageByClass(const AmerMarinePolicyInput& in) const;
    double rateBrokerageByAge(const AmerMarinePolicyInput& in) const;
    double rateBrokerageForTerm(const AmerMarinePolicyInput& in) const;
    double rateCommission(const AmerMarinePolicyInput& in) const;
    double rateDiscountByAge(const AmerMarinePolicyInput& in) const;
    double rateBrokerageByRoute(const AmerMarinePolicyInput& in) const;
    double rateSurchargeByClass(const AmerMarinePolicyInput& in) const;
    std::vector<std::string> validate(const AmerMarinePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
