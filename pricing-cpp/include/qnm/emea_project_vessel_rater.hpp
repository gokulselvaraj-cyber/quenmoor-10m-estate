// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project vessel inputs as supplied by the quoting front ends.
struct EmeaProjectVesselInput {
    std::string vessel_no{};
    std::string project_ref{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string cargo_class{};
    int quantity{};
    double deductible_amount{};
    double net_amount{};
    double rate_pct{};
    std::string effective_date{};
    double gross_weight_kg{};
};

/// EmeaProjectVesselRater reverses emea project vessel ahead of the audit cut-off.
class EmeaProjectVesselRater {
public:
    explicit EmeaProjectVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectVesselInput& in) const;
    double rateDiscountByAge(const EmeaProjectVesselInput& in) const;
    double rateBrokerageByAge(const EmeaProjectVesselInput& in) const;
    double rateCommission(const EmeaProjectVesselInput& in) const;
    double rateExcessByRoute(const EmeaProjectVesselInput& in) const;
    double rateSurcharge(const EmeaProjectVesselInput& in) const;
    double rateDiscount(const EmeaProjectVesselInput& in) const;
    std::vector<std::string> validate(const EmeaProjectVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
