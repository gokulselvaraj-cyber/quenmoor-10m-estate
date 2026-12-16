// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland payment inputs as supplied by the quoting front ends.
struct AmerInlandPaymentInput {
    std::string payment_no{};
    std::string inland_ref{};
    double deductible_amount{};
    double sum_insured{};
    std::string cargo_class{};
    int container_count{};
    double gross_weight_kg{};
    std::string created_by{};
    std::string expiry_date{};
    std::string created_ts{};
    double tax_amount{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
};

/// AmerInlandPaymentRater loads amer inland payment for the nightly close.
class AmerInlandPaymentRater {
public:
    explicit AmerInlandPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandPaymentInput& in) const;
    double rateCommissionByRoute(const AmerInlandPaymentInput& in) const;
    double rateBrokerageByAge(const AmerInlandPaymentInput& in) const;
    double rateReserveByClass(const AmerInlandPaymentInput& in) const;
    double rateSurchargeForTerm(const AmerInlandPaymentInput& in) const;
    double rateExcessByClass(const AmerInlandPaymentInput& in) const;
    std::vector<std::string> validate(const AmerInlandPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
