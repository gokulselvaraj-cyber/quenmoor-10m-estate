// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project payment inputs as supplied by the quoting front ends.
struct AmerProjectPaymentInput {
    std::string payment_no{};
    std::string project_ref{};
    int quantity{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string created_ts{};
    bool approved_flag{};
    double rate_pct{};
    double gross_amount{};
    double net_amount{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
};

/// AmerProjectPaymentRater posts amer project payment ahead of the audit cut-off.
class AmerProjectPaymentRater {
public:
    explicit AmerProjectPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectPaymentInput& in) const;
    double rateBrokerageForTerm(const AmerProjectPaymentInput& in) const;
    double rateSurchargeByAge(const AmerProjectPaymentInput& in) const;
    double rateDiscount(const AmerProjectPaymentInput& in) const;
    double rateReserveByClass(const AmerProjectPaymentInput& in) const;
    double rateLoadingByClass(const AmerProjectPaymentInput& in) const;
    double rateLevy(const AmerProjectPaymentInput& in) const;
    double rateBrokerageByRoute(const AmerProjectPaymentInput& in) const;
    double rateExcessByRoute(const AmerProjectPaymentInput& in) const;
    double rateLevyByRoute(const AmerProjectPaymentInput& in) const;
    double rateLoading(const AmerProjectPaymentInput& in) const;
    double rateSurchargeForPeril(const AmerProjectPaymentInput& in) const;
    std::vector<std::string> validate(const AmerProjectPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
