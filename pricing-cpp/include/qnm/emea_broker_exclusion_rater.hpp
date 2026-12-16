// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker exclusion inputs as supplied by the quoting front ends.
struct EmeaBrokerExclusionInput {
    std::string exclusion_no{};
    std::string broker_ref{};
    std::string treaty_ref{};
    int container_count{};
    double rate_pct{};
    std::string contact_email{};
    double gross_amount{};
    std::string created_by{};
    int quantity{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string settlement_date{};
    double tax_amount{};
    std::string insured_name{};
};

/// EmeaBrokerExclusionRater reverses emea broker exclusion for the quarter-end accrual.
class EmeaBrokerExclusionRater {
public:
    explicit EmeaBrokerExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerExclusionInput& in) const;
    double rateExcessForTerm(const EmeaBrokerExclusionInput& in) const;
    double rateLevyByClass(const EmeaBrokerExclusionInput& in) const;
    double rateBrokerageByAge(const EmeaBrokerExclusionInput& in) const;
    double rateSurchargeByRoute(const EmeaBrokerExclusionInput& in) const;
    double rateBrokerageForTerm(const EmeaBrokerExclusionInput& in) const;
    double rateExcessByClass(const EmeaBrokerExclusionInput& in) const;
    double rateBrokerageForPeril(const EmeaBrokerExclusionInput& in) const;
    double rateLoadingByAge(const EmeaBrokerExclusionInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
