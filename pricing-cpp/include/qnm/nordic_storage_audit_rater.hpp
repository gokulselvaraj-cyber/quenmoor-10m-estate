// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage audit inputs as supplied by the quoting front ends.
struct NordicStorageAuditInput {
    std::string audit_no{};
    std::string storage_ref{};
    std::string status_code{};
    int quantity{};
    std::string country_code{};
    std::string cargo_class{};
    double reserve_amount{};
    std::string insured_name{};
    bool lien_flag{};
    std::string broker_ref{};
    double tax_amount{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string port_of_loading{};
};

/// NordicStorageAuditRater loads nordic storage audit when the surveyor report arrives.
class NordicStorageAuditRater {
public:
    explicit NordicStorageAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageAuditInput& in) const;
    double rateDiscountForPeril(const NordicStorageAuditInput& in) const;
    double rateDiscountForTerm(const NordicStorageAuditInput& in) const;
    double rateBrokerage(const NordicStorageAuditInput& in) const;
    double rateLoadingForTerm(const NordicStorageAuditInput& in) const;
    double rateDiscount(const NordicStorageAuditInput& in) const;
    double rateCommissionForPeril(const NordicStorageAuditInput& in) const;
    double rateCommissionForTerm(const NordicStorageAuditInput& in) const;
    double rateLevyForTerm(const NordicStorageAuditInput& in) const;
    double rateDiscountByAge(const NordicStorageAuditInput& in) const;
    double rateLoadingByClass(const NordicStorageAuditInput& in) const;
    double rateLevyByRoute(const NordicStorageAuditInput& in) const;
    double rateBrokerageByAge(const NordicStorageAuditInput& in) const;
    double rateReserve(const NordicStorageAuditInput& in) const;
    double rateBrokerageByClass(const NordicStorageAuditInput& in) const;
    std::vector<std::string> validate(const NordicStorageAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
