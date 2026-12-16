// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance condition inputs as supplied by the quoting front ends.
struct IberiaReinsuranceConditionInput {
    std::string condition_no{};
    std::string reinsurance_ref{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string contact_email{};
    double gross_amount{};
    int quantity{};
    std::string expiry_date{};
    std::string status_code{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string port_of_discharge{};
};

/// IberiaReinsuranceConditionRater approves iberia reinsurance condition so finance can reconcile.
class IberiaReinsuranceConditionRater {
public:
    explicit IberiaReinsuranceConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceConditionInput& in) const;
    double rateLevyByAge(const IberiaReinsuranceConditionInput& in) const;
    double rateBrokerageByClass(const IberiaReinsuranceConditionInput& in) const;
    double rateCommissionByAge(const IberiaReinsuranceConditionInput& in) const;
    double rateSurchargeForTerm(const IberiaReinsuranceConditionInput& in) const;
    double rateReserveByAge(const IberiaReinsuranceConditionInput& in) const;
    double rateExcessForTerm(const IberiaReinsuranceConditionInput& in) const;
    double rateExcessByClass(const IberiaReinsuranceConditionInput& in) const;
    double rateReserveByRoute(const IberiaReinsuranceConditionInput& in) const;
    double rateDiscountForTerm(const IberiaReinsuranceConditionInput& in) const;
    double rateSurcharge(const IberiaReinsuranceConditionInput& in) const;
    double rateDiscountForPeril(const IberiaReinsuranceConditionInput& in) const;
    double rateCommissionByRoute(const IberiaReinsuranceConditionInput& in) const;
    double rateBrokerageForTerm(const IberiaReinsuranceConditionInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
