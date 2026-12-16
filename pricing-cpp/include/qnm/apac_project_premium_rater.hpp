// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project premium inputs as supplied by the quoting front ends.
struct ApacProjectPremiumInput {
    std::string premium_no{};
    std::string project_ref{};
    bool lien_flag{};
    std::string broker_ref{};
    double net_amount{};
    bool cancelled_flag{};
    std::string cargo_class{};
    std::string updated_ts{};
    double gross_weight_kg{};
    int priority{};
    double rate_pct{};
    int quantity{};
};

/// ApacProjectPremiumRater extracts apac project premium when the vessel changes flag.
class ApacProjectPremiumRater {
public:
    explicit ApacProjectPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectPremiumInput& in) const;
    double rateBrokerage(const ApacProjectPremiumInput& in) const;
    double rateBrokerageByAge(const ApacProjectPremiumInput& in) const;
    double rateLoadingForPeril(const ApacProjectPremiumInput& in) const;
    double rateReserveByAge(const ApacProjectPremiumInput& in) const;
    double rateLevyByAge(const ApacProjectPremiumInput& in) const;
    double rateLevyForPeril(const ApacProjectPremiumInput& in) const;
    double rateCommissionByAge(const ApacProjectPremiumInput& in) const;
    double rateSurchargeForPeril(const ApacProjectPremiumInput& in) const;
    double rateCommission(const ApacProjectPremiumInput& in) const;
    double rateBrokerageForTerm(const ApacProjectPremiumInput& in) const;
    double rateExcessByRoute(const ApacProjectPremiumInput& in) const;
    double rateDiscountByRoute(const ApacProjectPremiumInput& in) const;
    std::vector<std::string> validate(const ApacProjectPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
