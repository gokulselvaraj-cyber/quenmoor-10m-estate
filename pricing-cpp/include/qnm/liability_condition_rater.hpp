// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability condition inputs as supplied by the quoting front ends.
struct LiabilityConditionInput {
    std::string condition_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string created_ts{};
    int priority{};
    double rate_pct{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string expiry_date{};
    std::string contact_email{};
};

/// LiabilityConditionRater recalculates liability condition for sanction screening.
class LiabilityConditionRater {
public:
    explicit LiabilityConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityConditionInput& in) const;
    double rateReserveByAge(const LiabilityConditionInput& in) const;
    double rateBrokerageByAge(const LiabilityConditionInput& in) const;
    double rateSurchargeByClass(const LiabilityConditionInput& in) const;
    double rateSurcharge(const LiabilityConditionInput& in) const;
    double rateCommission(const LiabilityConditionInput& in) const;
    double rateLoadingForTerm(const LiabilityConditionInput& in) const;
    double rateDiscountByAge(const LiabilityConditionInput& in) const;
    double rateExcessForTerm(const LiabilityConditionInput& in) const;
    double rateLoadingByRoute(const LiabilityConditionInput& in) const;
    double rateCommissionByClass(const LiabilityConditionInput& in) const;
    double rateLevyByClass(const LiabilityConditionInput& in) const;
    double rateSurchargeByRoute(const LiabilityConditionInput& in) const;
    double rateSurchargeForPeril(const LiabilityConditionInput& in) const;
    double rateLoadingByClass(const LiabilityConditionInput& in) const;
    std::vector<std::string> validate(const LiabilityConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
