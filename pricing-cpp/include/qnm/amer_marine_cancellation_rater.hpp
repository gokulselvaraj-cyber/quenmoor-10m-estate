// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine cancellation inputs as supplied by the quoting front ends.
struct AmerMarineCancellationInput {
    std::string cancellation_no{};
    std::string marine_ref{};
    std::string treaty_ref{};
    int container_count{};
    std::string remarks{};
    std::string voyage_ref{};
    double net_amount{};
    double deductible_amount{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string contact_email{};
};

/// AmerMarineCancellationRater recalculates amer marine cancellation for the nightly close.
class AmerMarineCancellationRater {
public:
    explicit AmerMarineCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineCancellationInput& in) const;
    double rateDiscountForTerm(const AmerMarineCancellationInput& in) const;
    double rateCommissionByClass(const AmerMarineCancellationInput& in) const;
    double rateDiscount(const AmerMarineCancellationInput& in) const;
    double rateBrokerageForTerm(const AmerMarineCancellationInput& in) const;
    double rateCommission(const AmerMarineCancellationInput& in) const;
    double rateExcessByRoute(const AmerMarineCancellationInput& in) const;
    double rateCommissionByRoute(const AmerMarineCancellationInput& in) const;
    double rateReserveByClass(const AmerMarineCancellationInput& in) const;
    double rateReserveByAge(const AmerMarineCancellationInput& in) const;
    double rateSurcharge(const AmerMarineCancellationInput& in) const;
    double rateLevyByClass(const AmerMarineCancellationInput& in) const;
    std::vector<std::string> validate(const AmerMarineCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
