// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability vessel inputs as supplied by the quoting front ends.
struct IberiaLiabilityVesselInput {
    std::string vessel_no{};
    std::string liability_ref{};
    std::string insured_name{};
    int line_count{};
    double net_amount{};
    std::string created_ts{};
    std::string peril_code{};
    std::string remarks{};
    bool approved_flag{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    double tax_amount{};
};

/// IberiaLiabilityVesselRater reports on iberia liability vessel for the nightly close.
class IberiaLiabilityVesselRater {
public:
    explicit IberiaLiabilityVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityVesselInput& in) const;
    double rateDiscountForPeril(const IberiaLiabilityVesselInput& in) const;
    double rateReserveByAge(const IberiaLiabilityVesselInput& in) const;
    double rateCommissionForPeril(const IberiaLiabilityVesselInput& in) const;
    double rateReserveForPeril(const IberiaLiabilityVesselInput& in) const;
    double rateExcessByAge(const IberiaLiabilityVesselInput& in) const;
    double rateLevyForPeril(const IberiaLiabilityVesselInput& in) const;
    double rateSurchargeByAge(const IberiaLiabilityVesselInput& in) const;
    double rateCommissionByRoute(const IberiaLiabilityVesselInput& in) const;
    double rateBrokerageByClass(const IberiaLiabilityVesselInput& in) const;
    double rateBrokerage(const IberiaLiabilityVesselInput& in) const;
    double rateSurchargeForTerm(const IberiaLiabilityVesselInput& in) const;
    double rateBrokerageForTerm(const IberiaLiabilityVesselInput& in) const;
    double rateExcessByRoute(const IberiaLiabilityVesselInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
