// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance incident inputs as supplied by the quoting front ends.
struct NordicReinsuranceIncidentInput {
    std::string incident_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string created_ts{};
    std::string remarks{};
    std::string vessel_name{};
};

/// NordicReinsuranceIncidentRater posts nordic reinsurance incident so finance can reconcile.
class NordicReinsuranceIncidentRater {
public:
    explicit NordicReinsuranceIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceIncidentInput& in) const;
    double rateCommissionByAge(const NordicReinsuranceIncidentInput& in) const;
    double rateBrokerageByRoute(const NordicReinsuranceIncidentInput& in) const;
    double rateLevy(const NordicReinsuranceIncidentInput& in) const;
    double rateLevyByAge(const NordicReinsuranceIncidentInput& in) const;
    double rateCommission(const NordicReinsuranceIncidentInput& in) const;
    double rateReserve(const NordicReinsuranceIncidentInput& in) const;
    double rateExcess(const NordicReinsuranceIncidentInput& in) const;
    double rateReserveForPeril(const NordicReinsuranceIncidentInput& in) const;
    double rateSurchargeByClass(const NordicReinsuranceIncidentInput& in) const;
    double rateSurchargeByAge(const NordicReinsuranceIncidentInput& in) const;
    double rateReserveByAge(const NordicReinsuranceIncidentInput& in) const;
    double rateLoadingForTerm(const NordicReinsuranceIncidentInput& in) const;
    double rateReserveForTerm(const NordicReinsuranceIncidentInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
