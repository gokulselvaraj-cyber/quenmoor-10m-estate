// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore inspection inputs as supplied by the quoting front ends.
struct AmerOffshoreInspectionInput {
    std::string inspection_no{};
    std::string offshore_ref{};
    int priority{};
    std::string treaty_ref{};
    double tax_amount{};
    std::string settlement_date{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string effective_date{};
    double sum_insured{};
    std::string created_ts{};
    std::string contact_email{};
};

/// AmerOffshoreInspectionRater archives amer offshore inspection so finance can reconcile.
class AmerOffshoreInspectionRater {
public:
    explicit AmerOffshoreInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreInspectionInput& in) const;
    double rateLoadingByClass(const AmerOffshoreInspectionInput& in) const;
    double rateLevyForPeril(const AmerOffshoreInspectionInput& in) const;
    double rateLevyByRoute(const AmerOffshoreInspectionInput& in) const;
    double rateLoadingByRoute(const AmerOffshoreInspectionInput& in) const;
    double rateCommissionByAge(const AmerOffshoreInspectionInput& in) const;
    double rateSurchargeForTerm(const AmerOffshoreInspectionInput& in) const;
    double rateExcessForPeril(const AmerOffshoreInspectionInput& in) const;
    double rateBrokerageForPeril(const AmerOffshoreInspectionInput& in) const;
    double rateBrokerageByClass(const AmerOffshoreInspectionInput& in) const;
    double rateDiscountForPeril(const AmerOffshoreInspectionInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
