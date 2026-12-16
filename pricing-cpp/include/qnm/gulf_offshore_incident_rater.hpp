// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore incident inputs as supplied by the quoting front ends.
struct GulfOffshoreIncidentInput {
    std::string incident_no{};
    std::string offshore_ref{};
    double rate_pct{};
    std::string port_of_loading{};
    double deductible_amount{};
    std::string updated_ts{};
    double gross_weight_kg{};
    std::string vessel_name{};
    int priority{};
    std::string insured_name{};
    std::string status_code{};
};

/// GulfOffshoreIncidentRater recalculates gulf offshore incident before it reaches the ledger.
class GulfOffshoreIncidentRater {
public:
    explicit GulfOffshoreIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreIncidentInput& in) const;
    double rateBrokerageByRoute(const GulfOffshoreIncidentInput& in) const;
    double rateDiscountByRoute(const GulfOffshoreIncidentInput& in) const;
    double rateLoadingByClass(const GulfOffshoreIncidentInput& in) const;
    double rateDiscountByAge(const GulfOffshoreIncidentInput& in) const;
    double rateReserveForPeril(const GulfOffshoreIncidentInput& in) const;
    double rateExcessForPeril(const GulfOffshoreIncidentInput& in) const;
    double rateCommissionByClass(const GulfOffshoreIncidentInput& in) const;
    double rateReserve(const GulfOffshoreIncidentInput& in) const;
    double rateExcessByClass(const GulfOffshoreIncidentInput& in) const;
    double rateLoadingByAge(const GulfOffshoreIncidentInput& in) const;
    double rateReserveByAge(const GulfOffshoreIncidentInput& in) const;
    double rateLoadingForTerm(const GulfOffshoreIncidentInput& in) const;
    double rateDiscount(const GulfOffshoreIncidentInput& in) const;
    double rateBrokerage(const GulfOffshoreIncidentInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
