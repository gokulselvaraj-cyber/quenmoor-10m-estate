// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull payment inputs as supplied by the quoting front ends.
struct EmeaHullPaymentInput {
    std::string payment_no{};
    std::string hull_ref{};
    std::string country_code{};
    std::string created_by{};
    std::string cargo_class{};
    int container_count{};
    double tax_amount{};
    std::string peril_code{};
    double gross_weight_kg{};
    std::string broker_ref{};
    int quantity{};
    double deductible_amount{};
    int priority{};
    std::string vessel_name{};
};

/// EmeaHullPaymentRater allocates emea hull payment when the vessel changes flag.
class EmeaHullPaymentRater {
public:
    explicit EmeaHullPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullPaymentInput& in) const;
    double rateLevyByAge(const EmeaHullPaymentInput& in) const;
    double rateCommissionByRoute(const EmeaHullPaymentInput& in) const;
    double rateLevyForTerm(const EmeaHullPaymentInput& in) const;
    double rateCommissionByAge(const EmeaHullPaymentInput& in) const;
    double rateSurchargeByClass(const EmeaHullPaymentInput& in) const;
    double rateLevyByRoute(const EmeaHullPaymentInput& in) const;
    double rateExcessByRoute(const EmeaHullPaymentInput& in) const;
    double rateDiscountByClass(const EmeaHullPaymentInput& in) const;
    std::vector<std::string> validate(const EmeaHullPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
