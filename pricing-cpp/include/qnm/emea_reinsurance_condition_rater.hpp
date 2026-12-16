// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance condition inputs as supplied by the quoting front ends.
struct EmeaReinsuranceConditionInput {
    std::string condition_no{};
    std::string reinsurance_ref{};
    std::string effective_date{};
    double deductible_amount{};
    int line_count{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string contact_email{};
    double tax_amount{};
    int priority{};
    bool lien_flag{};
    double gross_weight_kg{};
    std::string updated_ts{};
};

/// EmeaReinsuranceConditionRater posts emea reinsurance condition ahead of the audit cut-off.
class EmeaReinsuranceConditionRater {
public:
    explicit EmeaReinsuranceConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceConditionInput& in) const;
    double rateReserve(const EmeaReinsuranceConditionInput& in) const;
    double rateCommissionByAge(const EmeaReinsuranceConditionInput& in) const;
    double rateLevyByRoute(const EmeaReinsuranceConditionInput& in) const;
    double rateSurcharge(const EmeaReinsuranceConditionInput& in) const;
    double rateExcessByClass(const EmeaReinsuranceConditionInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
