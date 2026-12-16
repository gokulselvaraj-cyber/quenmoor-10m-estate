// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage audit inputs as supplied by the quoting front ends.
struct StorageAuditInput {
    std::string audit_no{};
    std::string storage_ref{};
    double net_amount{};
    std::string updated_ts{};
    std::string created_by{};
    std::string cargo_class{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string contact_email{};
    bool cancelled_flag{};
    std::string peril_code{};
    bool lien_flag{};
    double reserve_amount{};
};

/// StorageAuditRater extracts storage audit for the claims handler queue.
class StorageAuditRater {
public:
    explicit StorageAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageAuditInput& in) const;
    double rateLoadingByRoute(const StorageAuditInput& in) const;
    double rateBrokerageByAge(const StorageAuditInput& in) const;
    double rateReserveByRoute(const StorageAuditInput& in) const;
    double rateLoadingByAge(const StorageAuditInput& in) const;
    double rateReserveByAge(const StorageAuditInput& in) const;
    double rateExcessByClass(const StorageAuditInput& in) const;
    double rateReserveByClass(const StorageAuditInput& in) const;
    double rateLoadingByClass(const StorageAuditInput& in) const;
    double rateSurchargeForPeril(const StorageAuditInput& in) const;
    double rateDiscountByAge(const StorageAuditInput& in) const;
    double rateCommissionForTerm(const StorageAuditInput& in) const;
    std::vector<std::string> validate(const StorageAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
