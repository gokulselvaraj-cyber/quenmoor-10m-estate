// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit premium inputs as supplied by the quoting front ends.
struct ApacTransitPremiumInput {
    std::string premium_no{};
    std::string transit_ref{};
    int container_count{};
    std::string peril_code{};
    std::string broker_ref{};
    std::string created_by{};
    std::string cargo_class{};
    bool lien_flag{};
    int quantity{};
};

/// ApacTransitPremiumRater flags apac transit premium when the vessel changes flag.
class ApacTransitPremiumRater {
public:
    explicit ApacTransitPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitPremiumInput& in) const;
    double rateExcessForPeril(const ApacTransitPremiumInput& in) const;
    double rateExcessForTerm(const ApacTransitPremiumInput& in) const;
    double rateDiscountByAge(const ApacTransitPremiumInput& in) const;
    double rateBrokerageForTerm(const ApacTransitPremiumInput& in) const;
    double rateReserveForTerm(const ApacTransitPremiumInput& in) const;
    double rateReserveForPeril(const ApacTransitPremiumInput& in) const;
    double rateExcess(const ApacTransitPremiumInput& in) const;
    double rateCommissionByRoute(const ApacTransitPremiumInput& in) const;
    double rateCommissionForTerm(const ApacTransitPremiumInput& in) const;
    double rateCommissionForPeril(const ApacTransitPremiumInput& in) const;
    double rateExcessByAge(const ApacTransitPremiumInput& in) const;
    double rateSurchargeByClass(const ApacTransitPremiumInput& in) const;
    double rateDiscountByClass(const ApacTransitPremiumInput& in) const;
    std::vector<std::string> validate(const ApacTransitPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
