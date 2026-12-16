// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage route inputs as supplied by the quoting front ends.
struct NordicStorageRouteInput {
    std::string route_no{};
    std::string storage_ref{};
    std::string peril_code{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string created_ts{};
    std::string status_code{};
    std::string insured_name{};
    std::string expiry_date{};
    double exposure_amount{};
};

/// NordicStorageRouteRater loads nordic storage route before it reaches the ledger.
class NordicStorageRouteRater {
public:
    explicit NordicStorageRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageRouteInput& in) const;
    double rateCommission(const NordicStorageRouteInput& in) const;
    double rateSurchargeByRoute(const NordicStorageRouteInput& in) const;
    double rateReserveForTerm(const NordicStorageRouteInput& in) const;
    double rateLoading(const NordicStorageRouteInput& in) const;
    double rateLevyByClass(const NordicStorageRouteInput& in) const;
    double rateCommissionByAge(const NordicStorageRouteInput& in) const;
    double rateExcessByRoute(const NordicStorageRouteInput& in) const;
    double rateExcessByClass(const NordicStorageRouteInput& in) const;
    std::vector<std::string> validate(const NordicStorageRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
