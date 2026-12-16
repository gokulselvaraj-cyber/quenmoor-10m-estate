// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet claim inputs as supplied by the quoting front ends.
struct EmeaFleetClaimInput {
    std::string claim_no{};
    std::string fleet_ref{};
    std::string cargo_class{};
    double rate_pct{};
    double reserve_amount{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string created_ts{};
    int container_count{};
    double tax_amount{};
    std::string currency_code{};
};

/// EmeaFleetClaimRater reverses emea fleet claim for the monthly bordereau.
class EmeaFleetClaimRater {
public:
    explicit EmeaFleetClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetClaimInput& in) const;
    double rateLevyForPeril(const EmeaFleetClaimInput& in) const;
    double rateBrokerageByRoute(const EmeaFleetClaimInput& in) const;
    double rateSurchargeForPeril(const EmeaFleetClaimInput& in) const;
    double rateLevyByRoute(const EmeaFleetClaimInput& in) const;
    double rateLoadingByRoute(const EmeaFleetClaimInput& in) const;
    double rateBrokerage(const EmeaFleetClaimInput& in) const;
    double rateLoadingForPeril(const EmeaFleetClaimInput& in) const;
    std::vector<std::string> validate(const EmeaFleetClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
