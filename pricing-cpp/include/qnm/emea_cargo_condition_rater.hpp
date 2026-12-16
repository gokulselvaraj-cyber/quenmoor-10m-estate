// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo condition inputs as supplied by the quoting front ends.
struct EmeaCargoConditionInput {
    std::string condition_no{};
    std::string cargo_ref{};
    int line_count{};
    std::string settlement_date{};
    std::string remarks{};
    double net_amount{};
    std::string currency_code{};
    double sum_insured{};
    bool approved_flag{};
    double gross_weight_kg{};
    int quantity{};
    std::string updated_ts{};
};

/// EmeaCargoConditionRater loads emea cargo condition ahead of the audit cut-off.
class EmeaCargoConditionRater {
public:
    explicit EmeaCargoConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoConditionInput& in) const;
    double rateDiscount(const EmeaCargoConditionInput& in) const;
    double rateLevyByAge(const EmeaCargoConditionInput& in) const;
    double rateExcessByRoute(const EmeaCargoConditionInput& in) const;
    double rateReserveByAge(const EmeaCargoConditionInput& in) const;
    double rateBrokerage(const EmeaCargoConditionInput& in) const;
    double rateCommissionByRoute(const EmeaCargoConditionInput& in) const;
    std::vector<std::string> validate(const EmeaCargoConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
