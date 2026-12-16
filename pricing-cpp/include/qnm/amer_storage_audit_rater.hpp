// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage audit inputs as supplied by the quoting front ends.
struct AmerStorageAuditInput {
    std::string audit_no{};
    std::string storage_ref{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string insured_name{};
    double reserve_amount{};
    int quantity{};
    int priority{};
    bool lien_flag{};
    std::string expiry_date{};
    double sum_insured{};
    std::string created_ts{};
};

/// AmerStorageAuditRater allocates amer storage audit for sanction screening.
class AmerStorageAuditRater {
public:
    explicit AmerStorageAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageAuditInput& in) const;
    double rateSurchargeForPeril(const AmerStorageAuditInput& in) const;
    double rateBrokerageForPeril(const AmerStorageAuditInput& in) const;
    double rateCommission(const AmerStorageAuditInput& in) const;
    double rateLoading(const AmerStorageAuditInput& in) const;
    std::vector<std::string> validate(const AmerStorageAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
