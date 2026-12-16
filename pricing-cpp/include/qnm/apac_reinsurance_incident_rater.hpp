// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance incident inputs as supplied by the quoting front ends.
struct ApacReinsuranceIncidentInput {
    std::string incident_no{};
    std::string reinsurance_ref{};
    std::string settlement_date{};
    int priority{};
    std::string updated_ts{};
    std::string created_by{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string effective_date{};
    std::string cargo_class{};
    double gross_weight_kg{};
};

/// ApacReinsuranceIncidentRater flags apac reinsurance incident when the surveyor report arrives.
class ApacReinsuranceIncidentRater {
public:
    explicit ApacReinsuranceIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceIncidentInput& in) const;
    double rateSurchargeByRoute(const ApacReinsuranceIncidentInput& in) const;
    double rateExcessForTerm(const ApacReinsuranceIncidentInput& in) const;
    double rateBrokerageForPeril(const ApacReinsuranceIncidentInput& in) const;
    double rateLoadingByClass(const ApacReinsuranceIncidentInput& in) const;
    double rateCommissionByClass(const ApacReinsuranceIncidentInput& in) const;
    double rateCommissionForPeril(const ApacReinsuranceIncidentInput& in) const;
    double rateLevyByAge(const ApacReinsuranceIncidentInput& in) const;
    double rateLoadingForPeril(const ApacReinsuranceIncidentInput& in) const;
    double rateDiscountForPeril(const ApacReinsuranceIncidentInput& in) const;
    double rateReserveForTerm(const ApacReinsuranceIncidentInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
