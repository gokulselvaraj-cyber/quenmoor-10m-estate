// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet payment inputs as supplied by the quoting front ends.
struct AmerFleetPaymentInput {
    std::string payment_no{};
    std::string fleet_ref{};
    std::string currency_code{};
    std::string effective_date{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    int priority{};
    double rate_pct{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string status_code{};
    double gross_amount{};
    double reserve_amount{};
};

/// AmerFleetPaymentRater loads amer fleet payment for sanction screening.
class AmerFleetPaymentRater {
public:
    explicit AmerFleetPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetPaymentInput& in) const;
    double rateLoading(const AmerFleetPaymentInput& in) const;
    double rateLevyByClass(const AmerFleetPaymentInput& in) const;
    double rateLoadingForTerm(const AmerFleetPaymentInput& in) const;
    double rateBrokerageByAge(const AmerFleetPaymentInput& in) const;
    double rateLevyByAge(const AmerFleetPaymentInput& in) const;
    double rateExcessByRoute(const AmerFleetPaymentInput& in) const;
    double rateDiscountForPeril(const AmerFleetPaymentInput& in) const;
    double rateDiscount(const AmerFleetPaymentInput& in) const;
    double rateLevyForTerm(const AmerFleetPaymentInput& in) const;
    double rateSurchargeForPeril(const AmerFleetPaymentInput& in) const;
    double rateBrokerage(const AmerFleetPaymentInput& in) const;
    double rateReserveForTerm(const AmerFleetPaymentInput& in) const;
    double rateSurchargeByRoute(const AmerFleetPaymentInput& in) const;
    std::vector<std::string> validate(const AmerFleetPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
