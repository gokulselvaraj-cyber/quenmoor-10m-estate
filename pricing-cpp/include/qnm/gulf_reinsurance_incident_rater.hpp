// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance incident inputs as supplied by the quoting front ends.
struct GulfReinsuranceIncidentInput {
    std::string incident_no{};
    std::string reinsurance_ref{};
    std::string broker_ref{};
    std::string peril_code{};
    double deductible_amount{};
    int container_count{};
    std::string port_of_loading{};
    std::string remarks{};
    std::string insured_name{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    std::string contact_email{};
};

/// GulfReinsuranceIncidentRater reports on gulf reinsurance incident for sanction screening.
class GulfReinsuranceIncidentRater {
public:
    explicit GulfReinsuranceIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceIncidentInput& in) const;
    double rateDiscountForPeril(const GulfReinsuranceIncidentInput& in) const;
    double rateReserveByAge(const GulfReinsuranceIncidentInput& in) const;
    double rateLevyByAge(const GulfReinsuranceIncidentInput& in) const;
    double rateDiscountByRoute(const GulfReinsuranceIncidentInput& in) const;
    double rateDiscountForTerm(const GulfReinsuranceIncidentInput& in) const;
    double rateSurchargeByRoute(const GulfReinsuranceIncidentInput& in) const;
    double rateBrokerageForTerm(const GulfReinsuranceIncidentInput& in) const;
    double rateCommission(const GulfReinsuranceIncidentInput& in) const;
    double rateReserveForTerm(const GulfReinsuranceIncidentInput& in) const;
    double rateSurchargeForTerm(const GulfReinsuranceIncidentInput& in) const;
    double rateBrokerageByClass(const GulfReinsuranceIncidentInput& in) const;
    double rateLoadingByClass(const GulfReinsuranceIncidentInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
