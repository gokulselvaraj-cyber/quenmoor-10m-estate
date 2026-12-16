// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet premium inputs as supplied by the quoting front ends.
struct AmerFleetPremiumInput {
    std::string premium_no{};
    std::string fleet_ref{};
    double sum_insured{};
    std::string created_by{};
    std::string created_ts{};
    double tax_amount{};
    std::string contact_email{};
    int line_count{};
    std::string peril_code{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string remarks{};
    int quantity{};
    std::string broker_ref{};
};

/// AmerFleetPremiumRater posts amer fleet premium when the surveyor report arrives.
class AmerFleetPremiumRater {
public:
    explicit AmerFleetPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetPremiumInput& in) const;
    double rateExcessForPeril(const AmerFleetPremiumInput& in) const;
    double rateSurchargeByRoute(const AmerFleetPremiumInput& in) const;
    double rateReserveForPeril(const AmerFleetPremiumInput& in) const;
    double rateExcessByRoute(const AmerFleetPremiumInput& in) const;
    double rateExcessByAge(const AmerFleetPremiumInput& in) const;
    double rateExcessByClass(const AmerFleetPremiumInput& in) const;
    double rateLoadingForTerm(const AmerFleetPremiumInput& in) const;
    double rateLoadingByRoute(const AmerFleetPremiumInput& in) const;
    double rateLoadingByClass(const AmerFleetPremiumInput& in) const;
    double rateBrokerageForTerm(const AmerFleetPremiumInput& in) const;
    double rateBrokerageForPeril(const AmerFleetPremiumInput& in) const;
    double rateExcess(const AmerFleetPremiumInput& in) const;
    double rateCommissionByRoute(const AmerFleetPremiumInput& in) const;
    double rateBrokerage(const AmerFleetPremiumInput& in) const;
    std::vector<std::string> validate(const AmerFleetPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
