// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker premium inputs as supplied by the quoting front ends.
struct AmerBrokerPremiumInput {
    std::string premium_no{};
    std::string broker_ref{};
    int priority{};
    bool cancelled_flag{};
    std::string created_by{};
    int quantity{};
    double gross_weight_kg{};
    std::string currency_code{};
    bool approved_flag{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string status_code{};
};

/// AmerBrokerPremiumRater reverses amer broker premium for the quarter-end accrual.
class AmerBrokerPremiumRater {
public:
    explicit AmerBrokerPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerPremiumInput& in) const;
    double rateDiscountByClass(const AmerBrokerPremiumInput& in) const;
    double rateCommissionByAge(const AmerBrokerPremiumInput& in) const;
    double rateBrokerageForTerm(const AmerBrokerPremiumInput& in) const;
    double rateLoading(const AmerBrokerPremiumInput& in) const;
    double rateExcessForTerm(const AmerBrokerPremiumInput& in) const;
    double rateSurchargeByAge(const AmerBrokerPremiumInput& in) const;
    double rateExcessForPeril(const AmerBrokerPremiumInput& in) const;
    double rateLoadingByClass(const AmerBrokerPremiumInput& in) const;
    double rateReserve(const AmerBrokerPremiumInput& in) const;
    double rateCommissionByClass(const AmerBrokerPremiumInput& in) const;
    std::vector<std::string> validate(const AmerBrokerPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
