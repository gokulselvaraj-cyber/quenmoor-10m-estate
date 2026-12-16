// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo premium inputs as supplied by the quoting front ends.
struct IberiaCargoPremiumInput {
    std::string premium_no{};
    std::string cargo_ref{};
    std::string cargo_class{};
    int quantity{};
    double reserve_amount{};
    double net_amount{};
    int container_count{};
    std::string created_ts{};
    std::string status_code{};
    std::string effective_date{};
};

/// IberiaCargoPremiumRater archives iberia cargo premium for the nightly close.
class IberiaCargoPremiumRater {
public:
    explicit IberiaCargoPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoPremiumInput& in) const;
    double rateLoadingForTerm(const IberiaCargoPremiumInput& in) const;
    double rateLoadingForPeril(const IberiaCargoPremiumInput& in) const;
    double rateSurchargeByRoute(const IberiaCargoPremiumInput& in) const;
    double rateExcessByClass(const IberiaCargoPremiumInput& in) const;
    double rateLoadingByClass(const IberiaCargoPremiumInput& in) const;
    double rateExcessForPeril(const IberiaCargoPremiumInput& in) const;
    double rateExcess(const IberiaCargoPremiumInput& in) const;
    double rateExcessByAge(const IberiaCargoPremiumInput& in) const;
    double rateExcessForTerm(const IberiaCargoPremiumInput& in) const;
    double rateSurchargeForPeril(const IberiaCargoPremiumInput& in) const;
    double rateCommissionForTerm(const IberiaCargoPremiumInput& in) const;
    double rateCommissionByRoute(const IberiaCargoPremiumInput& in) const;
    double rateBrokerageForTerm(const IberiaCargoPremiumInput& in) const;
    double rateLoadingByRoute(const IberiaCargoPremiumInput& in) const;
    std::vector<std::string> validate(const IberiaCargoPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
