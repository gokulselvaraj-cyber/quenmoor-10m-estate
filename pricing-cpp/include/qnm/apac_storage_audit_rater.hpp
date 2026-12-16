// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage audit inputs as supplied by the quoting front ends.
struct ApacStorageAuditInput {
    std::string audit_no{};
    std::string storage_ref{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string expiry_date{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string surveyor_ref{};
    int priority{};
    std::string broker_ref{};
};

/// ApacStorageAuditRater recalculates apac storage audit for sanction screening.
class ApacStorageAuditRater {
public:
    explicit ApacStorageAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageAuditInput& in) const;
    double rateExcessByClass(const ApacStorageAuditInput& in) const;
    double rateCommissionByClass(const ApacStorageAuditInput& in) const;
    double rateLevy(const ApacStorageAuditInput& in) const;
    double rateExcessForTerm(const ApacStorageAuditInput& in) const;
    double rateSurchargeForPeril(const ApacStorageAuditInput& in) const;
    double rateReserveForTerm(const ApacStorageAuditInput& in) const;
    double rateExcess(const ApacStorageAuditInput& in) const;
    double rateSurchargeByRoute(const ApacStorageAuditInput& in) const;
    double rateLevyByClass(const ApacStorageAuditInput& in) const;
    double rateExcessByRoute(const ApacStorageAuditInput& in) const;
    double rateBrokerageForTerm(const ApacStorageAuditInput& in) const;
    double rateExcessForPeril(const ApacStorageAuditInput& in) const;
    std::vector<std::string> validate(const ApacStorageAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
