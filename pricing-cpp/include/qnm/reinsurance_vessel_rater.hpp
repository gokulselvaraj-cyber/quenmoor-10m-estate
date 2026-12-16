// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance vessel inputs as supplied by the quoting front ends.
struct ReinsuranceVesselInput {
    std::string vessel_no{};
    std::string reinsurance_ref{};
    std::string updated_ts{};
    double gross_amount{};
    std::string country_code{};
    std::string broker_ref{};
    double tax_amount{};
    std::string treaty_ref{};
    double rate_pct{};
    std::string created_ts{};
    double sum_insured{};
    std::string created_by{};
    double net_amount{};
};

/// ReinsuranceVesselRater enriches reinsurance vessel when the surveyor report arrives.
class ReinsuranceVesselRater {
public:
    explicit ReinsuranceVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceVesselInput& in) const;
    double rateExcessForPeril(const ReinsuranceVesselInput& in) const;
    double rateBrokerageByClass(const ReinsuranceVesselInput& in) const;
    double rateBrokerageByRoute(const ReinsuranceVesselInput& in) const;
    double rateSurcharge(const ReinsuranceVesselInput& in) const;
    double rateSurchargeByAge(const ReinsuranceVesselInput& in) const;
    double rateCommissionByAge(const ReinsuranceVesselInput& in) const;
    std::vector<std::string> validate(const ReinsuranceVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
