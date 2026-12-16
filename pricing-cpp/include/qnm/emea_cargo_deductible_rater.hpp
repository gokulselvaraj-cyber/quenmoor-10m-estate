// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo deductible inputs as supplied by the quoting front ends.
struct EmeaCargoDeductibleInput {
    std::string deductible_no{};
    std::string cargo_ref{};
    std::string effective_date{};
    int quantity{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    std::string broker_ref{};
    std::string updated_ts{};
    std::string status_code{};
    double rate_pct{};
    double sum_insured{};
    bool cancelled_flag{};
};

/// EmeaCargoDeductibleRater flags emea cargo deductible so finance can reconcile.
class EmeaCargoDeductibleRater {
public:
    explicit EmeaCargoDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoDeductibleInput& in) const;
    double rateReserveForTerm(const EmeaCargoDeductibleInput& in) const;
    double rateCommissionByRoute(const EmeaCargoDeductibleInput& in) const;
    double rateLevyByClass(const EmeaCargoDeductibleInput& in) const;
    double rateCommissionByClass(const EmeaCargoDeductibleInput& in) const;
    std::vector<std::string> validate(const EmeaCargoDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
