// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet manifest inputs as supplied by the quoting front ends.
struct AmerFleetManifestInput {
    std::string manifest_no{};
    std::string fleet_ref{};
    int quantity{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string currency_code{};
    std::string peril_code{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    double net_amount{};
    std::string updated_ts{};
    int priority{};
};

/// AmerFleetManifestRater reconciles amer fleet manifest before it reaches the ledger.
class AmerFleetManifestRater {
public:
    explicit AmerFleetManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetManifestInput& in) const;
    double rateDiscountByRoute(const AmerFleetManifestInput& in) const;
    double rateReserveForPeril(const AmerFleetManifestInput& in) const;
    double rateBrokerage(const AmerFleetManifestInput& in) const;
    double rateLoadingForTerm(const AmerFleetManifestInput& in) const;
    double rateDiscountForTerm(const AmerFleetManifestInput& in) const;
    double rateCommissionByAge(const AmerFleetManifestInput& in) const;
    double rateBrokerageByClass(const AmerFleetManifestInput& in) const;
    double rateBrokerageByAge(const AmerFleetManifestInput& in) const;
    double rateReserveByClass(const AmerFleetManifestInput& in) const;
    std::vector<std::string> validate(const AmerFleetManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
