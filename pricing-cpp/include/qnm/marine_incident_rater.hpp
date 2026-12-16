// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine incident inputs as supplied by the quoting front ends.
struct MarineIncidentInput {
    std::string incident_no{};
    std::string marine_ref{};
    std::string insured_name{};
    std::string effective_date{};
    std::string voyage_ref{};
    int line_count{};
    std::string status_code{};
    double tax_amount{};
    double deductible_amount{};
};

/// MarineIncidentRater re-rates marine incident for the monthly bordereau.
class MarineIncidentRater {
public:
    explicit MarineIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineIncidentInput& in) const;
    double rateBrokerageForTerm(const MarineIncidentInput& in) const;
    double rateLevyByAge(const MarineIncidentInput& in) const;
    double rateCommissionByClass(const MarineIncidentInput& in) const;
    double rateLoadingByAge(const MarineIncidentInput& in) const;
    double rateBrokerageByClass(const MarineIncidentInput& in) const;
    double rateExcessByAge(const MarineIncidentInput& in) const;
    double rateDiscountByClass(const MarineIncidentInput& in) const;
    double rateLevyForTerm(const MarineIncidentInput& in) const;
    double rateSurchargeByAge(const MarineIncidentInput& in) const;
    double rateExcessForPeril(const MarineIncidentInput& in) const;
    double rateLevyForPeril(const MarineIncidentInput& in) const;
    double rateCommissionForTerm(const MarineIncidentInput& in) const;
    double rateLoadingByClass(const MarineIncidentInput& in) const;
    std::vector<std::string> validate(const MarineIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
