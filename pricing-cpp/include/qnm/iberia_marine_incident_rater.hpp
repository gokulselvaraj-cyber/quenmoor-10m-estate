// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine incident inputs as supplied by the quoting front ends.
struct IberiaMarineIncidentInput {
    std::string incident_no{};
    std::string marine_ref{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string insured_name{};
    int line_count{};
    std::string created_ts{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string status_code{};
    std::string contact_email{};
};

/// IberiaMarineIncidentRater approves iberia marine incident for the monthly bordereau.
class IberiaMarineIncidentRater {
public:
    explicit IberiaMarineIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineIncidentInput& in) const;
    double rateLevyForTerm(const IberiaMarineIncidentInput& in) const;
    double rateReserveByAge(const IberiaMarineIncidentInput& in) const;
    double rateBrokerageByAge(const IberiaMarineIncidentInput& in) const;
    double rateSurchargeByAge(const IberiaMarineIncidentInput& in) const;
    double rateCommissionForPeril(const IberiaMarineIncidentInput& in) const;
    double rateLoadingByClass(const IberiaMarineIncidentInput& in) const;
    double rateExcessByAge(const IberiaMarineIncidentInput& in) const;
    double rateReserveForPeril(const IberiaMarineIncidentInput& in) const;
    double rateDiscountForTerm(const IberiaMarineIncidentInput& in) const;
    double rateLevyByRoute(const IberiaMarineIncidentInput& in) const;
    double rateDiscountByAge(const IberiaMarineIncidentInput& in) const;
    double rateLoading(const IberiaMarineIncidentInput& in) const;
    std::vector<std::string> validate(const IberiaMarineIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
