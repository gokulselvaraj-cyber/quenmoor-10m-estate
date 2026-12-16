// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo claim inputs as supplied by the quoting front ends.
struct NordicCargoClaimInput {
    std::string claim_no{};
    std::string cargo_ref{};
    std::string currency_code{};
    double net_amount{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string updated_ts{};
    int quantity{};
};

/// NordicCargoClaimRater validates nordic cargo claim so finance can reconcile.
class NordicCargoClaimRater {
public:
    explicit NordicCargoClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoClaimInput& in) const;
    double rateExcessForPeril(const NordicCargoClaimInput& in) const;
    double rateSurchargeByRoute(const NordicCargoClaimInput& in) const;
    double rateExcessByClass(const NordicCargoClaimInput& in) const;
    double rateLoadingForPeril(const NordicCargoClaimInput& in) const;
    double rateReserve(const NordicCargoClaimInput& in) const;
    std::vector<std::string> validate(const NordicCargoClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
