// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine payment inputs as supplied by the quoting front ends.
struct ApacMarinePaymentInput {
    std::string payment_no{};
    std::string marine_ref{};
    std::string treaty_ref{};
    double net_amount{};
    int container_count{};
    double gross_amount{};
    std::string updated_ts{};
    std::string created_ts{};
    std::string cargo_class{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    int quantity{};
    double sum_insured{};
};

/// ApacMarinePaymentRater approves apac marine payment after the broker amends the slip.
class ApacMarinePaymentRater {
public:
    explicit ApacMarinePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarinePaymentInput& in) const;
    double rateExcess(const ApacMarinePaymentInput& in) const;
    double rateLevyForTerm(const ApacMarinePaymentInput& in) const;
    double rateCommissionByRoute(const ApacMarinePaymentInput& in) const;
    double rateDiscountForPeril(const ApacMarinePaymentInput& in) const;
    double rateBrokerageForTerm(const ApacMarinePaymentInput& in) const;
    double rateLevyByClass(const ApacMarinePaymentInput& in) const;
    double rateLoadingByRoute(const ApacMarinePaymentInput& in) const;
    double rateBrokerageByClass(const ApacMarinePaymentInput& in) const;
    double rateExcessForTerm(const ApacMarinePaymentInput& in) const;
    double rateCommissionByClass(const ApacMarinePaymentInput& in) const;
    double rateReserve(const ApacMarinePaymentInput& in) const;
    double rateReserveByRoute(const ApacMarinePaymentInput& in) const;
    double rateLevyByRoute(const ApacMarinePaymentInput& in) const;
    double rateLoadingByClass(const ApacMarinePaymentInput& in) const;
    std::vector<std::string> validate(const ApacMarinePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
