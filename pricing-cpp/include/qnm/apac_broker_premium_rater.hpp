// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker premium inputs as supplied by the quoting front ends.
struct ApacBrokerPremiumInput {
    std::string premium_no{};
    std::string broker_ref{};
    double gross_weight_kg{};
    int quantity{};
    std::string created_by{};
    int line_count{};
    std::string created_ts{};
    bool lien_flag{};
    bool cancelled_flag{};
    std::string country_code{};
    int priority{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
};

/// ApacBrokerPremiumRater archives apac broker premium for the nightly close.
class ApacBrokerPremiumRater {
public:
    explicit ApacBrokerPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerPremiumInput& in) const;
    double rateBrokerageByClass(const ApacBrokerPremiumInput& in) const;
    double rateLevyForPeril(const ApacBrokerPremiumInput& in) const;
    double rateSurchargeForTerm(const ApacBrokerPremiumInput& in) const;
    double rateReserveByClass(const ApacBrokerPremiumInput& in) const;
    double rateDiscountByRoute(const ApacBrokerPremiumInput& in) const;
    double rateCommissionForPeril(const ApacBrokerPremiumInput& in) const;
    double rateLoadingByClass(const ApacBrokerPremiumInput& in) const;
    double rateLoadingForPeril(const ApacBrokerPremiumInput& in) const;
    double rateDiscountForPeril(const ApacBrokerPremiumInput& in) const;
    std::vector<std::string> validate(const ApacBrokerPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
