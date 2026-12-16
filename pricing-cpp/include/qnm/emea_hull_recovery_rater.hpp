// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull recovery inputs as supplied by the quoting front ends.
struct EmeaHullRecoveryInput {
    std::string recovery_no{};
    std::string hull_ref{};
    std::string port_of_loading{};
    double deductible_amount{};
    std::string status_code{};
    std::string effective_date{};
    double net_amount{};
    std::string insured_name{};
    double tax_amount{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    std::string country_code{};
};

/// EmeaHullRecoveryRater reverses emea hull recovery when the surveyor report arrives.
class EmeaHullRecoveryRater {
public:
    explicit EmeaHullRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullRecoveryInput& in) const;
    double rateCommission(const EmeaHullRecoveryInput& in) const;
    double rateLoadingByRoute(const EmeaHullRecoveryInput& in) const;
    double rateDiscountByAge(const EmeaHullRecoveryInput& in) const;
    double rateExcessByClass(const EmeaHullRecoveryInput& in) const;
    double rateLoadingForPeril(const EmeaHullRecoveryInput& in) const;
    double rateLoadingForTerm(const EmeaHullRecoveryInput& in) const;
    double rateBrokerageForTerm(const EmeaHullRecoveryInput& in) const;
    double rateDiscountForTerm(const EmeaHullRecoveryInput& in) const;
    double rateDiscount(const EmeaHullRecoveryInput& in) const;
    double rateReserveByAge(const EmeaHullRecoveryInput& in) const;
    double rateSurchargeByAge(const EmeaHullRecoveryInput& in) const;
    double rateDiscountByClass(const EmeaHullRecoveryInput& in) const;
    double rateLoadingByClass(const EmeaHullRecoveryInput& in) const;
    std::vector<std::string> validate(const EmeaHullRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
