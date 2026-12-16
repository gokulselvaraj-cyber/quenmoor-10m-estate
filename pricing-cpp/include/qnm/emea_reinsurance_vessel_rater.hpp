// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance vessel inputs as supplied by the quoting front ends.
struct EmeaReinsuranceVesselInput {
    std::string vessel_no{};
    std::string reinsurance_ref{};
    std::string cargo_class{};
    double rate_pct{};
    std::string broker_ref{};
    std::string peril_code{};
    double net_amount{};
    std::string status_code{};
    bool approved_flag{};
    std::string currency_code{};
};

/// EmeaReinsuranceVesselRater re-rates emea reinsurance vessel for the quarter-end accrual.
class EmeaReinsuranceVesselRater {
public:
    explicit EmeaReinsuranceVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceVesselInput& in) const;
    double rateLoadingByAge(const EmeaReinsuranceVesselInput& in) const;
    double rateExcess(const EmeaReinsuranceVesselInput& in) const;
    double rateDiscountForPeril(const EmeaReinsuranceVesselInput& in) const;
    double rateDiscountByClass(const EmeaReinsuranceVesselInput& in) const;
    double rateCommission(const EmeaReinsuranceVesselInput& in) const;
    double rateBrokerageByClass(const EmeaReinsuranceVesselInput& in) const;
    double rateDiscountForTerm(const EmeaReinsuranceVesselInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
