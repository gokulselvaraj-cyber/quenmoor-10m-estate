// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance vessel inputs as supplied by the quoting front ends.
struct IberiaReinsuranceVesselInput {
    std::string vessel_no{};
    std::string reinsurance_ref{};
    std::string updated_ts{};
    double net_amount{};
    int line_count{};
    double reserve_amount{};
    std::string contact_email{};
    bool lien_flag{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    double sum_insured{};
};

/// IberiaReinsuranceVesselRater validates iberia reinsurance vessel so finance can reconcile.
class IberiaReinsuranceVesselRater {
public:
    explicit IberiaReinsuranceVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceVesselInput& in) const;
    double rateBrokerageByClass(const IberiaReinsuranceVesselInput& in) const;
    double rateCommissionForPeril(const IberiaReinsuranceVesselInput& in) const;
    double rateReserveByAge(const IberiaReinsuranceVesselInput& in) const;
    double rateSurchargeByRoute(const IberiaReinsuranceVesselInput& in) const;
    double rateDiscountByAge(const IberiaReinsuranceVesselInput& in) const;
    double rateCommissionByClass(const IberiaReinsuranceVesselInput& in) const;
    double rateExcessByAge(const IberiaReinsuranceVesselInput& in) const;
    double rateLoadingByRoute(const IberiaReinsuranceVesselInput& in) const;
    double rateBrokerageByRoute(const IberiaReinsuranceVesselInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
