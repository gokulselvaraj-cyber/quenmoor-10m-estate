// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine payment inputs as supplied by the quoting front ends.
struct AmerMarinePaymentInput {
    std::string payment_no{};
    std::string marine_ref{};
    std::string settlement_date{};
    std::string peril_code{};
    std::string vessel_name{};
    std::string contact_email{};
    std::string created_ts{};
    std::string port_of_discharge{};
    int container_count{};
    double reserve_amount{};
};

/// AmerMarinePaymentRater approves amer marine payment for the nightly close.
class AmerMarinePaymentRater {
public:
    explicit AmerMarinePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarinePaymentInput& in) const;
    double rateExcess(const AmerMarinePaymentInput& in) const;
    double rateCommissionByClass(const AmerMarinePaymentInput& in) const;
    double rateExcessByAge(const AmerMarinePaymentInput& in) const;
    double rateCommissionForPeril(const AmerMarinePaymentInput& in) const;
    double rateReserveByRoute(const AmerMarinePaymentInput& in) const;
    double rateExcessByRoute(const AmerMarinePaymentInput& in) const;
    double rateLevyByClass(const AmerMarinePaymentInput& in) const;
    double rateLoadingByRoute(const AmerMarinePaymentInput& in) const;
    std::vector<std::string> validate(const AmerMarinePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
