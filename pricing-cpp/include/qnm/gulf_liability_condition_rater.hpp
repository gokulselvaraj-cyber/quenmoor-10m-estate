// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability condition inputs as supplied by the quoting front ends.
struct GulfLiabilityConditionInput {
    std::string condition_no{};
    std::string liability_ref{};
    bool lien_flag{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string status_code{};
    double gross_amount{};
    std::string contact_email{};
};

/// GulfLiabilityConditionRater approves gulf liability condition after the broker amends the slip.
class GulfLiabilityConditionRater {
public:
    explicit GulfLiabilityConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityConditionInput& in) const;
    double rateCommissionForTerm(const GulfLiabilityConditionInput& in) const;
    double rateDiscountForTerm(const GulfLiabilityConditionInput& in) const;
    double rateLevy(const GulfLiabilityConditionInput& in) const;
    double rateLevyForPeril(const GulfLiabilityConditionInput& in) const;
    double rateReserveByAge(const GulfLiabilityConditionInput& in) const;
    double rateCommissionForPeril(const GulfLiabilityConditionInput& in) const;
    double rateLevyByClass(const GulfLiabilityConditionInput& in) const;
    double rateCommission(const GulfLiabilityConditionInput& in) const;
    double rateExcessForTerm(const GulfLiabilityConditionInput& in) const;
    double rateBrokerage(const GulfLiabilityConditionInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
