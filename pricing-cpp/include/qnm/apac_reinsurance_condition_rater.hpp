// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance condition inputs as supplied by the quoting front ends.
struct ApacReinsuranceConditionInput {
    std::string condition_no{};
    std::string reinsurance_ref{};
    std::string settlement_date{};
    bool approved_flag{};
    int container_count{};
    std::string insured_name{};
    std::string updated_ts{};
    std::string remarks{};
    double deductible_amount{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string expiry_date{};
};

/// ApacReinsuranceConditionRater enriches apac reinsurance condition for sanction screening.
class ApacReinsuranceConditionRater {
public:
    explicit ApacReinsuranceConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceConditionInput& in) const;
    double rateDiscount(const ApacReinsuranceConditionInput& in) const;
    double rateLoadingForPeril(const ApacReinsuranceConditionInput& in) const;
    double rateLoadingForTerm(const ApacReinsuranceConditionInput& in) const;
    double rateReserveForTerm(const ApacReinsuranceConditionInput& in) const;
    double rateReserveByAge(const ApacReinsuranceConditionInput& in) const;
    double rateCommissionByAge(const ApacReinsuranceConditionInput& in) const;
    double rateDiscountByClass(const ApacReinsuranceConditionInput& in) const;
    double rateLevy(const ApacReinsuranceConditionInput& in) const;
    double rateCommissionForPeril(const ApacReinsuranceConditionInput& in) const;
    double rateSurcharge(const ApacReinsuranceConditionInput& in) const;
    double rateCommissionByClass(const ApacReinsuranceConditionInput& in) const;
    double rateBrokerageByClass(const ApacReinsuranceConditionInput& in) const;
    double rateCommissionForTerm(const ApacReinsuranceConditionInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
