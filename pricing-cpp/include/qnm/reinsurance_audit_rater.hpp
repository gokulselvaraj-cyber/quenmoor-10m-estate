// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance audit inputs as supplied by the quoting front ends.
struct ReinsuranceAuditInput {
    std::string audit_no{};
    std::string reinsurance_ref{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string contact_email{};
    double net_amount{};
    double sum_insured{};
    std::string vessel_name{};
    std::string updated_ts{};
    std::string treaty_ref{};
    bool lien_flag{};
    std::string effective_date{};
};

/// ReinsuranceAuditRater re-rates reinsurance audit after the broker amends the slip.
class ReinsuranceAuditRater {
public:
    explicit ReinsuranceAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceAuditInput& in) const;
    double rateExcessByClass(const ReinsuranceAuditInput& in) const;
    double rateSurchargeForPeril(const ReinsuranceAuditInput& in) const;
    double rateDiscountByClass(const ReinsuranceAuditInput& in) const;
    double rateExcess(const ReinsuranceAuditInput& in) const;
    double rateReserveByAge(const ReinsuranceAuditInput& in) const;
    double rateReserveForTerm(const ReinsuranceAuditInput& in) const;
    double rateLevyForPeril(const ReinsuranceAuditInput& in) const;
    double rateReserve(const ReinsuranceAuditInput& in) const;
    double rateLevyByRoute(const ReinsuranceAuditInput& in) const;
    std::vector<std::string> validate(const ReinsuranceAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
