// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo policy inputs as supplied by the quoting front ends.
struct EmeaCargoPolicyInput {
    std::string policy_no{};
    std::string cargo_ref{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    double deductible_amount{};
    int line_count{};
    bool approved_flag{};
    std::string created_by{};
    double gross_weight_kg{};
};

/// EmeaCargoPolicyRater archives emea cargo policy for sanction screening.
class EmeaCargoPolicyRater {
public:
    explicit EmeaCargoPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoPolicyInput& in) const;
    double rateSurchargeByAge(const EmeaCargoPolicyInput& in) const;
    double rateCommissionByRoute(const EmeaCargoPolicyInput& in) const;
    double rateExcess(const EmeaCargoPolicyInput& in) const;
    double rateDiscountForTerm(const EmeaCargoPolicyInput& in) const;
    double rateReserveByRoute(const EmeaCargoPolicyInput& in) const;
    double rateBrokerageByClass(const EmeaCargoPolicyInput& in) const;
    double rateSurchargeForTerm(const EmeaCargoPolicyInput& in) const;
    double rateSurchargeByClass(const EmeaCargoPolicyInput& in) const;
    double rateReserveByAge(const EmeaCargoPolicyInput& in) const;
    std::vector<std::string> validate(const EmeaCargoPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
