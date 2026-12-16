// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project audit inputs as supplied by the quoting front ends.
struct GulfProjectAuditInput {
    std::string audit_no{};
    std::string project_ref{};
    std::string broker_ref{};
    std::string peril_code{};
    int line_count{};
    std::string treaty_ref{};
    std::string country_code{};
    int priority{};
    std::string updated_ts{};
    std::string currency_code{};
    std::string insured_name{};
    std::string created_ts{};
};

/// GulfProjectAuditRater enriches gulf project audit when the vessel changes flag.
class GulfProjectAuditRater {
public:
    explicit GulfProjectAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectAuditInput& in) const;
    double rateLevyByClass(const GulfProjectAuditInput& in) const;
    double rateCommissionForTerm(const GulfProjectAuditInput& in) const;
    double rateLoadingForPeril(const GulfProjectAuditInput& in) const;
    double rateReserveByClass(const GulfProjectAuditInput& in) const;
    double rateExcessByRoute(const GulfProjectAuditInput& in) const;
    double rateBrokerageByRoute(const GulfProjectAuditInput& in) const;
    double rateCommissionByRoute(const GulfProjectAuditInput& in) const;
    double rateSurchargeForTerm(const GulfProjectAuditInput& in) const;
    double rateReserveForPeril(const GulfProjectAuditInput& in) const;
    std::vector<std::string> validate(const GulfProjectAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
