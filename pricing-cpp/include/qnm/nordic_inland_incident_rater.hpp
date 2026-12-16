// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland incident inputs as supplied by the quoting front ends.
struct NordicInlandIncidentInput {
    std::string incident_no{};
    std::string inland_ref{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string country_code{};
    bool approved_flag{};
    int line_count{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string updated_ts{};
    int container_count{};
    std::string vessel_name{};
};

/// NordicInlandIncidentRater validates nordic inland incident when the vessel changes flag.
class NordicInlandIncidentRater {
public:
    explicit NordicInlandIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandIncidentInput& in) const;
    double rateExcessForTerm(const NordicInlandIncidentInput& in) const;
    double rateCommissionByAge(const NordicInlandIncidentInput& in) const;
    double rateLoading(const NordicInlandIncidentInput& in) const;
    double rateLevyByClass(const NordicInlandIncidentInput& in) const;
    double rateDiscountByRoute(const NordicInlandIncidentInput& in) const;
    double rateCommissionByClass(const NordicInlandIncidentInput& in) const;
    double rateReserveForTerm(const NordicInlandIncidentInput& in) const;
    double rateSurcharge(const NordicInlandIncidentInput& in) const;
    double rateDiscountForPeril(const NordicInlandIncidentInput& in) const;
    double rateCommissionByRoute(const NordicInlandIncidentInput& in) const;
    double rateSurchargeForTerm(const NordicInlandIncidentInput& in) const;
    double rateBrokerageByRoute(const NordicInlandIncidentInput& in) const;
    std::vector<std::string> validate(const NordicInlandIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
