// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull reserve inputs as supplied by the quoting front ends.
struct AmerHullReserveInput {
    std::string reserve_no{};
    std::string hull_ref{};
    int priority{};
    int quantity{};
    std::string status_code{};
    double deductible_amount{};
    std::string effective_date{};
    std::string contact_email{};
    double tax_amount{};
    double net_amount{};
    double gross_amount{};
};

/// AmerHullReserveRater archives amer hull reserve before it reaches the ledger.
class AmerHullReserveRater {
public:
    explicit AmerHullReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullReserveInput& in) const;
    double rateReserveByClass(const AmerHullReserveInput& in) const;
    double rateCommission(const AmerHullReserveInput& in) const;
    double rateLevyByRoute(const AmerHullReserveInput& in) const;
    double rateExcessByAge(const AmerHullReserveInput& in) const;
    double rateBrokerageByAge(const AmerHullReserveInput& in) const;
    double rateSurcharge(const AmerHullReserveInput& in) const;
    double rateExcess(const AmerHullReserveInput& in) const;
    double rateDiscountByClass(const AmerHullReserveInput& in) const;
    double rateExcessByClass(const AmerHullReserveInput& in) const;
    double rateLoadingForTerm(const AmerHullReserveInput& in) const;
    double rateDiscount(const AmerHullReserveInput& in) const;
    double rateExcessByRoute(const AmerHullReserveInput& in) const;
    std::vector<std::string> validate(const AmerHullReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
