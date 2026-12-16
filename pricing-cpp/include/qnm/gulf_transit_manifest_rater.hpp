// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit manifest inputs as supplied by the quoting front ends.
struct GulfTransitManifestInput {
    std::string manifest_no{};
    std::string transit_ref{};
    std::string surveyor_ref{};
    double tax_amount{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string remarks{};
    std::string treaty_ref{};
    double sum_insured{};
    int quantity{};
    std::string broker_ref{};
    double reserve_amount{};
    bool approved_flag{};
    double rate_pct{};
};

/// GulfTransitManifestRater reconciles gulf transit manifest for the quarter-end accrual.
class GulfTransitManifestRater {
public:
    explicit GulfTransitManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitManifestInput& in) const;
    double rateExcessForPeril(const GulfTransitManifestInput& in) const;
    double rateReserve(const GulfTransitManifestInput& in) const;
    double rateBrokerageByRoute(const GulfTransitManifestInput& in) const;
    double rateDiscountByAge(const GulfTransitManifestInput& in) const;
    double rateLoadingByAge(const GulfTransitManifestInput& in) const;
    double rateBrokerage(const GulfTransitManifestInput& in) const;
    double rateLevy(const GulfTransitManifestInput& in) const;
    double rateDiscountByClass(const GulfTransitManifestInput& in) const;
    double rateSurchargeByAge(const GulfTransitManifestInput& in) const;
    double rateReserveByClass(const GulfTransitManifestInput& in) const;
    double rateLevyForPeril(const GulfTransitManifestInput& in) const;
    std::vector<std::string> validate(const GulfTransitManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
