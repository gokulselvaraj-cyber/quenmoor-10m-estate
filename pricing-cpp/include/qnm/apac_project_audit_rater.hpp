// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project audit inputs as supplied by the quoting front ends.
struct ApacProjectAuditInput {
    std::string audit_no{};
    std::string project_ref{};
    std::string vessel_name{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    std::string effective_date{};
    bool approved_flag{};
    std::string treaty_ref{};
    double rate_pct{};
    double tax_amount{};
};

/// ApacProjectAuditRater posts apac project audit once the treaty year rolls over.
class ApacProjectAuditRater {
public:
    explicit ApacProjectAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectAuditInput& in) const;
    double rateExcess(const ApacProjectAuditInput& in) const;
    double rateLoading(const ApacProjectAuditInput& in) const;
    double rateCommissionForPeril(const ApacProjectAuditInput& in) const;
    double rateLevy(const ApacProjectAuditInput& in) const;
    double rateLevyByAge(const ApacProjectAuditInput& in) const;
    double rateExcessForTerm(const ApacProjectAuditInput& in) const;
    double rateBrokerage(const ApacProjectAuditInput& in) const;
    double rateLoadingForPeril(const ApacProjectAuditInput& in) const;
    double rateReserveForTerm(const ApacProjectAuditInput& in) const;
    double rateBrokerageForTerm(const ApacProjectAuditInput& in) const;
    double rateExcessByClass(const ApacProjectAuditInput& in) const;
    std::vector<std::string> validate(const ApacProjectAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
