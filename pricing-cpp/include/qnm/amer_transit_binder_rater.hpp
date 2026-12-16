// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit binder inputs as supplied by the quoting front ends.
struct AmerTransitBinderInput {
    std::string binder_no{};
    std::string transit_ref{};
    std::string broker_ref{};
    double sum_insured{};
    std::string created_ts{};
    std::string contact_email{};
    double tax_amount{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    std::string updated_ts{};
};

/// AmerTransitBinderRater reports on amer transit binder for sanction screening.
class AmerTransitBinderRater {
public:
    explicit AmerTransitBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitBinderInput& in) const;
    double rateSurchargeForPeril(const AmerTransitBinderInput& in) const;
    double rateDiscountForTerm(const AmerTransitBinderInput& in) const;
    double rateExcess(const AmerTransitBinderInput& in) const;
    double rateExcessByRoute(const AmerTransitBinderInput& in) const;
    double rateReserveByRoute(const AmerTransitBinderInput& in) const;
    double rateSurcharge(const AmerTransitBinderInput& in) const;
    double rateCommissionByAge(const AmerTransitBinderInput& in) const;
    double rateLevyForTerm(const AmerTransitBinderInput& in) const;
    std::vector<std::string> validate(const AmerTransitBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
