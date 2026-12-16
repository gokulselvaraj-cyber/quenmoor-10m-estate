// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage audit inputs as supplied by the quoting front ends.
struct EmeaStorageAuditInput {
    std::string audit_no{};
    std::string storage_ref{};
    std::string insured_name{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string created_ts{};
    std::string port_of_discharge{};
    std::string expiry_date{};
};

/// EmeaStorageAuditRater enriches emea storage audit for sanction screening.
class EmeaStorageAuditRater {
public:
    explicit EmeaStorageAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageAuditInput& in) const;
    double rateDiscountForPeril(const EmeaStorageAuditInput& in) const;
    double rateExcessByRoute(const EmeaStorageAuditInput& in) const;
    double rateLoading(const EmeaStorageAuditInput& in) const;
    double rateSurchargeForTerm(const EmeaStorageAuditInput& in) const;
    double rateLevyForPeril(const EmeaStorageAuditInput& in) const;
    double rateSurchargeByClass(const EmeaStorageAuditInput& in) const;
    double rateLevy(const EmeaStorageAuditInput& in) const;
    std::vector<std::string> validate(const EmeaStorageAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
