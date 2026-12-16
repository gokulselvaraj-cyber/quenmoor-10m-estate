// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore vessel inputs as supplied by the quoting front ends.
struct IberiaOffshoreVesselInput {
    std::string vessel_no{};
    std::string offshore_ref{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    std::string updated_ts{};
    int line_count{};
    double sum_insured{};
    std::string voyage_ref{};
    bool lien_flag{};
    std::string created_by{};
    double reserve_amount{};
    std::string contact_email{};
};

/// IberiaOffshoreVesselRater extracts iberia offshore vessel after the broker amends the slip.
class IberiaOffshoreVesselRater {
public:
    explicit IberiaOffshoreVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreVesselInput& in) const;
    double rateDiscountByAge(const IberiaOffshoreVesselInput& in) const;
    double rateBrokerageForPeril(const IberiaOffshoreVesselInput& in) const;
    double rateCommissionForTerm(const IberiaOffshoreVesselInput& in) const;
    double rateSurchargeByRoute(const IberiaOffshoreVesselInput& in) const;
    double rateExcessByRoute(const IberiaOffshoreVesselInput& in) const;
    double rateBrokerageForTerm(const IberiaOffshoreVesselInput& in) const;
    double rateReserveByClass(const IberiaOffshoreVesselInput& in) const;
    double rateBrokerageByClass(const IberiaOffshoreVesselInput& in) const;
    double rateReserveByRoute(const IberiaOffshoreVesselInput& in) const;
    double rateLevyByAge(const IberiaOffshoreVesselInput& in) const;
    double rateSurchargeForTerm(const IberiaOffshoreVesselInput& in) const;
    double rateDiscountForTerm(const IberiaOffshoreVesselInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
