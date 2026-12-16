// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore incident inputs as supplied by the quoting front ends.
struct ApacOffshoreIncidentInput {
    std::string incident_no{};
    std::string offshore_ref{};
    std::string currency_code{};
    std::string insured_name{};
    std::string contact_email{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    double gross_amount{};
};

/// ApacOffshoreIncidentRater posts apac offshore incident ahead of the audit cut-off.
class ApacOffshoreIncidentRater {
public:
    explicit ApacOffshoreIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreIncidentInput& in) const;
    double rateCommissionForTerm(const ApacOffshoreIncidentInput& in) const;
    double rateLevy(const ApacOffshoreIncidentInput& in) const;
    double rateExcessForPeril(const ApacOffshoreIncidentInput& in) const;
    double rateExcessByAge(const ApacOffshoreIncidentInput& in) const;
    double rateLevyByAge(const ApacOffshoreIncidentInput& in) const;
    double rateReserveByAge(const ApacOffshoreIncidentInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
