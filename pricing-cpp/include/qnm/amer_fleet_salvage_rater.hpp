// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet salvage inputs as supplied by the quoting front ends.
struct AmerFleetSalvageInput {
    std::string salvage_no{};
    std::string fleet_ref{};
    std::string remarks{};
    double rate_pct{};
    int line_count{};
    std::string vessel_name{};
    std::string expiry_date{};
    std::string broker_ref{};
    std::string currency_code{};
};

/// AmerFleetSalvageRater enriches amer fleet salvage when the vessel changes flag.
class AmerFleetSalvageRater {
public:
    explicit AmerFleetSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetSalvageInput& in) const;
    double rateBrokerageForTerm(const AmerFleetSalvageInput& in) const;
    double rateDiscount(const AmerFleetSalvageInput& in) const;
    double rateReserveForTerm(const AmerFleetSalvageInput& in) const;
    double rateExcessByClass(const AmerFleetSalvageInput& in) const;
    double rateExcess(const AmerFleetSalvageInput& in) const;
    std::vector<std::string> validate(const AmerFleetSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
