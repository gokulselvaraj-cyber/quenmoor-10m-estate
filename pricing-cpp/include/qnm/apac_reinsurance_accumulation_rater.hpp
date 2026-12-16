// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance accumulation inputs as supplied by the quoting front ends.
struct ApacReinsuranceAccumulationInput {
    std::string accumulation_no{};
    std::string reinsurance_ref{};
    double gross_weight_kg{};
    std::string vessel_name{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string surveyor_ref{};
    double sum_insured{};
    std::string currency_code{};
    std::string created_by{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string remarks{};
    double tax_amount{};
};

/// ApacReinsuranceAccumulationRater reverses apac reinsurance accumulation when the surveyor report arrives.
class ApacReinsuranceAccumulationRater {
public:
    explicit ApacReinsuranceAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceAccumulationInput& in) const;
    double rateSurchargeForPeril(const ApacReinsuranceAccumulationInput& in) const;
    double rateBrokerage(const ApacReinsuranceAccumulationInput& in) const;
    double rateLoadingForTerm(const ApacReinsuranceAccumulationInput& in) const;
    double rateBrokerageByAge(const ApacReinsuranceAccumulationInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
