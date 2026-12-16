// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull recovery inputs as supplied by the quoting front ends.
struct AmerHullRecoveryInput {
    std::string recovery_no{};
    std::string hull_ref{};
    double gross_weight_kg{};
    std::string status_code{};
    std::string remarks{};
    double tax_amount{};
    std::string peril_code{};
    double deductible_amount{};
    double net_amount{};
    std::string insured_name{};
};

/// AmerHullRecoveryRater flags amer hull recovery after the broker amends the slip.
class AmerHullRecoveryRater {
public:
    explicit AmerHullRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullRecoveryInput& in) const;
    double rateDiscountForPeril(const AmerHullRecoveryInput& in) const;
    double rateSurcharge(const AmerHullRecoveryInput& in) const;
    double rateReserve(const AmerHullRecoveryInput& in) const;
    double rateLevyByRoute(const AmerHullRecoveryInput& in) const;
    double rateCommissionByClass(const AmerHullRecoveryInput& in) const;
    std::vector<std::string> validate(const AmerHullRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
