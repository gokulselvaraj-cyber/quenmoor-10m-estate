// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage tariff inputs as supplied by the quoting front ends.
struct AmerStorageTariffInput {
    std::string tariff_no{};
    std::string storage_ref{};
    std::string voyage_ref{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string created_ts{};
    bool approved_flag{};
    double reserve_amount{};
};

/// AmerStorageTariffRater re-rates amer storage tariff for the claims handler queue.
class AmerStorageTariffRater {
public:
    explicit AmerStorageTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageTariffInput& in) const;
    double rateSurchargeByAge(const AmerStorageTariffInput& in) const;
    double rateCommissionForPeril(const AmerStorageTariffInput& in) const;
    double rateCommissionByRoute(const AmerStorageTariffInput& in) const;
    double rateLoadingByRoute(const AmerStorageTariffInput& in) const;
    double rateExcessByAge(const AmerStorageTariffInput& in) const;
    double rateLoadingByClass(const AmerStorageTariffInput& in) const;
    double rateLevy(const AmerStorageTariffInput& in) const;
    double rateLevyByAge(const AmerStorageTariffInput& in) const;
    std::vector<std::string> validate(const AmerStorageTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
