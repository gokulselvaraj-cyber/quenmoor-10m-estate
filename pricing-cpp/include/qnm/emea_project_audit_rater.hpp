// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project audit inputs as supplied by the quoting front ends.
struct EmeaProjectAuditInput {
    std::string audit_no{};
    std::string project_ref{};
    double net_amount{};
    std::string status_code{};
    double reserve_amount{};
    double deductible_amount{};
    int quantity{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    std::string expiry_date{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string settlement_date{};
    std::string created_ts{};
};

/// EmeaProjectAuditRater enriches emea project audit for sanction screening.
class EmeaProjectAuditRater {
public:
    explicit EmeaProjectAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectAuditInput& in) const;
    double rateCommissionByAge(const EmeaProjectAuditInput& in) const;
    double rateReserveForTerm(const EmeaProjectAuditInput& in) const;
    double rateExcessForPeril(const EmeaProjectAuditInput& in) const;
    double rateLoading(const EmeaProjectAuditInput& in) const;
    double rateLevyByAge(const EmeaProjectAuditInput& in) const;
    double rateBrokerageByClass(const EmeaProjectAuditInput& in) const;
    double rateExcess(const EmeaProjectAuditInput& in) const;
    double rateLoadingByClass(const EmeaProjectAuditInput& in) const;
    double rateSurcharge(const EmeaProjectAuditInput& in) const;
    double rateReserveForPeril(const EmeaProjectAuditInput& in) const;
    double rateCommissionForPeril(const EmeaProjectAuditInput& in) const;
    double rateDiscount(const EmeaProjectAuditInput& in) const;
    std::vector<std::string> validate(const EmeaProjectAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
