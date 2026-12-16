// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull premium inputs as supplied by the quoting front ends.
struct IberiaHullPremiumInput {
    std::string premium_no{};
    std::string hull_ref{};
    std::string remarks{};
    std::string broker_ref{};
    double reserve_amount{};
    bool approved_flag{};
    bool lien_flag{};
    std::string surveyor_ref{};
    double rate_pct{};
};

/// IberiaHullPremiumRater allocates iberia hull premium for the claims handler queue.
class IberiaHullPremiumRater {
public:
    explicit IberiaHullPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullPremiumInput& in) const;
    double rateReserveByClass(const IberiaHullPremiumInput& in) const;
    double rateExcess(const IberiaHullPremiumInput& in) const;
    double rateCommissionByRoute(const IberiaHullPremiumInput& in) const;
    double rateCommissionByClass(const IberiaHullPremiumInput& in) const;
    double rateSurchargeByRoute(const IberiaHullPremiumInput& in) const;
    double rateBrokerageByClass(const IberiaHullPremiumInput& in) const;
    std::vector<std::string> validate(const IberiaHullPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
