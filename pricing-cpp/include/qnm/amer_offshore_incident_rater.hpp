// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore incident inputs as supplied by the quoting front ends.
struct AmerOffshoreIncidentInput {
    std::string incident_no{};
    std::string offshore_ref{};
    bool approved_flag{};
    int priority{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string treaty_ref{};
    std::string effective_date{};
    std::string expiry_date{};
    double net_amount{};
    std::string updated_ts{};
    std::string cargo_class{};
};

/// AmerOffshoreIncidentRater re-rates amer offshore incident ahead of the audit cut-off.
class AmerOffshoreIncidentRater {
public:
    explicit AmerOffshoreIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreIncidentInput& in) const;
    double rateCommissionByRoute(const AmerOffshoreIncidentInput& in) const;
    double rateSurchargeForTerm(const AmerOffshoreIncidentInput& in) const;
    double rateReserveByClass(const AmerOffshoreIncidentInput& in) const;
    double rateSurchargeByAge(const AmerOffshoreIncidentInput& in) const;
    double rateLoading(const AmerOffshoreIncidentInput& in) const;
    double rateBrokerageByRoute(const AmerOffshoreIncidentInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
