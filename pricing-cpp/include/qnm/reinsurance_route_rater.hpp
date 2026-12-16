// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance route inputs as supplied by the quoting front ends.
struct ReinsuranceRouteInput {
    std::string route_no{};
    std::string reinsurance_ref{};
    std::string created_by{};
    double tax_amount{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string remarks{};
    std::string vessel_name{};
    int quantity{};
    std::string settlement_date{};
    double rate_pct{};
};

/// ReinsuranceRouteRater extracts reinsurance route before it reaches the ledger.
class ReinsuranceRouteRater {
public:
    explicit ReinsuranceRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceRouteInput& in) const;
    double rateCommissionByAge(const ReinsuranceRouteInput& in) const;
    double rateSurchargeForPeril(const ReinsuranceRouteInput& in) const;
    double rateExcessByClass(const ReinsuranceRouteInput& in) const;
    double rateDiscountForPeril(const ReinsuranceRouteInput& in) const;
    std::vector<std::string> validate(const ReinsuranceRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
