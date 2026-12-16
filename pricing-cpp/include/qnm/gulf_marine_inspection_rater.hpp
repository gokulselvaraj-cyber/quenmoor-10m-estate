// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine inspection inputs as supplied by the quoting front ends.
struct GulfMarineInspectionInput {
    std::string inspection_no{};
    std::string marine_ref{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    std::string peril_code{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    double net_amount{};
    std::string remarks{};
    double gross_weight_kg{};
};

/// GulfMarineInspectionRater recalculates gulf marine inspection after the broker amends the slip.
class GulfMarineInspectionRater {
public:
    explicit GulfMarineInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineInspectionInput& in) const;
    double rateSurchargeByRoute(const GulfMarineInspectionInput& in) const;
    double rateCommission(const GulfMarineInspectionInput& in) const;
    double rateBrokerageByRoute(const GulfMarineInspectionInput& in) const;
    double rateExcessForTerm(const GulfMarineInspectionInput& in) const;
    double rateCommissionForPeril(const GulfMarineInspectionInput& in) const;
    double rateExcessByRoute(const GulfMarineInspectionInput& in) const;
    double rateLoadingByClass(const GulfMarineInspectionInput& in) const;
    double rateBrokerage(const GulfMarineInspectionInput& in) const;
    double rateLoadingForPeril(const GulfMarineInspectionInput& in) const;
    double rateReserveByRoute(const GulfMarineInspectionInput& in) const;
    double rateLevyByRoute(const GulfMarineInspectionInput& in) const;
    double rateLoadingByRoute(const GulfMarineInspectionInput& in) const;
    double rateReserveByClass(const GulfMarineInspectionInput& in) const;
    double rateReserveByAge(const GulfMarineInspectionInput& in) const;
    std::vector<std::string> validate(const GulfMarineInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
