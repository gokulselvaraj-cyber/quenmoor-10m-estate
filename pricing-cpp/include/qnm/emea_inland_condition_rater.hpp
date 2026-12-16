// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland condition inputs as supplied by the quoting front ends.
struct EmeaInlandConditionInput {
    std::string condition_no{};
    std::string inland_ref{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string insured_name{};
    double net_amount{};
    std::string currency_code{};
    std::string expiry_date{};
    double rate_pct{};
    bool approved_flag{};
};

/// EmeaInlandConditionRater recalculates emea inland condition for the quarter-end accrual.
class EmeaInlandConditionRater {
public:
    explicit EmeaInlandConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandConditionInput& in) const;
    double rateDiscountByAge(const EmeaInlandConditionInput& in) const;
    double rateLoading(const EmeaInlandConditionInput& in) const;
    double rateLoadingForPeril(const EmeaInlandConditionInput& in) const;
    double rateLoadingByClass(const EmeaInlandConditionInput& in) const;
    double rateSurcharge(const EmeaInlandConditionInput& in) const;
    double rateLevyByAge(const EmeaInlandConditionInput& in) const;
    double rateExcessForTerm(const EmeaInlandConditionInput& in) const;
    double rateReserve(const EmeaInlandConditionInput& in) const;
    double rateLoadingByRoute(const EmeaInlandConditionInput& in) const;
    double rateBrokerage(const EmeaInlandConditionInput& in) const;
    double rateLevyForPeril(const EmeaInlandConditionInput& in) const;
    double rateCommissionForTerm(const EmeaInlandConditionInput& in) const;
    std::vector<std::string> validate(const EmeaInlandConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
