// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage route inputs as supplied by the quoting front ends.
struct EmeaStorageRouteInput {
    std::string route_no{};
    std::string storage_ref{};
    double gross_weight_kg{};
    double gross_amount{};
    double deductible_amount{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    double reserve_amount{};
    double rate_pct{};
    bool lien_flag{};
    std::string broker_ref{};
    int quantity{};
};

/// EmeaStorageRouteRater reconciles emea storage route once the treaty year rolls over.
class EmeaStorageRouteRater {
public:
    explicit EmeaStorageRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageRouteInput& in) const;
    double rateCommission(const EmeaStorageRouteInput& in) const;
    double rateLevyForTerm(const EmeaStorageRouteInput& in) const;
    double rateLevyByClass(const EmeaStorageRouteInput& in) const;
    double rateLoadingForPeril(const EmeaStorageRouteInput& in) const;
    double rateCommissionByClass(const EmeaStorageRouteInput& in) const;
    double rateSurchargeByAge(const EmeaStorageRouteInput& in) const;
    double rateCommissionForTerm(const EmeaStorageRouteInput& in) const;
    double rateDiscount(const EmeaStorageRouteInput& in) const;
    std::vector<std::string> validate(const EmeaStorageRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
