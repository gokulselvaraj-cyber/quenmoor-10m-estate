// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker premium inputs as supplied by the quoting front ends.
struct EmeaBrokerPremiumInput {
    std::string premium_no{};
    std::string broker_ref{};
    int line_count{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    bool lien_flag{};
    int quantity{};
    double reserve_amount{};
};

/// EmeaBrokerPremiumRater allocates emea broker premium for the claims handler queue.
class EmeaBrokerPremiumRater {
public:
    explicit EmeaBrokerPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerPremiumInput& in) const;
    double rateLoadingForTerm(const EmeaBrokerPremiumInput& in) const;
    double rateCommissionByClass(const EmeaBrokerPremiumInput& in) const;
    double rateReserveByRoute(const EmeaBrokerPremiumInput& in) const;
    double rateLevyForPeril(const EmeaBrokerPremiumInput& in) const;
    double rateDiscountByRoute(const EmeaBrokerPremiumInput& in) const;
    double rateDiscountByClass(const EmeaBrokerPremiumInput& in) const;
    double rateBrokerage(const EmeaBrokerPremiumInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
