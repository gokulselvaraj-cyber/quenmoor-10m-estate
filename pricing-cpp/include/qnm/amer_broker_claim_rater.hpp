// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker claim inputs as supplied by the quoting front ends.
struct AmerBrokerClaimInput {
    std::string claim_no{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string effective_date{};
    double reserve_amount{};
    double rate_pct{};
    std::string settlement_date{};
    double sum_insured{};
    std::string created_ts{};
    std::string port_of_discharge{};
    double net_amount{};
    bool approved_flag{};
    std::string port_of_loading{};
};

/// AmerBrokerClaimRater reports on amer broker claim after the broker amends the slip.
class AmerBrokerClaimRater {
public:
    explicit AmerBrokerClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerClaimInput& in) const;
    double rateDiscountByRoute(const AmerBrokerClaimInput& in) const;
    double rateDiscountForPeril(const AmerBrokerClaimInput& in) const;
    double rateLoadingByAge(const AmerBrokerClaimInput& in) const;
    double rateSurcharge(const AmerBrokerClaimInput& in) const;
    double rateDiscountByAge(const AmerBrokerClaimInput& in) const;
    double rateCommissionByRoute(const AmerBrokerClaimInput& in) const;
    double rateExcessByRoute(const AmerBrokerClaimInput& in) const;
    double rateLoadingForTerm(const AmerBrokerClaimInput& in) const;
    double rateReserveByRoute(const AmerBrokerClaimInput& in) const;
    double rateBrokerageForTerm(const AmerBrokerClaimInput& in) const;
    double rateExcessByClass(const AmerBrokerClaimInput& in) const;
    double rateSurchargeByClass(const AmerBrokerClaimInput& in) const;
    std::vector<std::string> validate(const AmerBrokerClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
