// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet depot inputs as supplied by the quoting front ends.
struct AmerFleetDepotInput {
    std::string depot_no{};
    std::string fleet_ref{};
    bool approved_flag{};
    std::string created_ts{};
    bool cancelled_flag{};
    std::string country_code{};
    std::string cargo_class{};
    int priority{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string effective_date{};
    std::string expiry_date{};
};

/// AmerFleetDepotRater reverses amer fleet depot so finance can reconcile.
class AmerFleetDepotRater {
public:
    explicit AmerFleetDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetDepotInput& in) const;
    double rateExcessByAge(const AmerFleetDepotInput& in) const;
    double rateReserveForPeril(const AmerFleetDepotInput& in) const;
    double rateCommissionForPeril(const AmerFleetDepotInput& in) const;
    double rateExcessForPeril(const AmerFleetDepotInput& in) const;
    double rateLoading(const AmerFleetDepotInput& in) const;
    double rateSurchargeByClass(const AmerFleetDepotInput& in) const;
    double rateExcess(const AmerFleetDepotInput& in) const;
    std::vector<std::string> validate(const AmerFleetDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
