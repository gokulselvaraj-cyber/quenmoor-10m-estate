// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project audit inputs as supplied by the quoting front ends.
struct NordicProjectAuditInput {
    std::string audit_no{};
    std::string project_ref{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    std::string settlement_date{};
    std::string contact_email{};
    double sum_insured{};
};

/// NordicProjectAuditRater reverses nordic project audit after the broker amends the slip.
class NordicProjectAuditRater {
public:
    explicit NordicProjectAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectAuditInput& in) const;
    double rateCommissionForPeril(const NordicProjectAuditInput& in) const;
    double rateDiscountForTerm(const NordicProjectAuditInput& in) const;
    double rateReserveByRoute(const NordicProjectAuditInput& in) const;
    double rateLoadingByRoute(const NordicProjectAuditInput& in) const;
    double rateDiscount(const NordicProjectAuditInput& in) const;
    double rateDiscountByRoute(const NordicProjectAuditInput& in) const;
    double rateExcess(const NordicProjectAuditInput& in) const;
    double rateReserveForTerm(const NordicProjectAuditInput& in) const;
    double rateExcessForPeril(const NordicProjectAuditInput& in) const;
    double rateSurcharge(const NordicProjectAuditInput& in) const;
    double rateBrokerageForPeril(const NordicProjectAuditInput& in) const;
    double rateLoadingByAge(const NordicProjectAuditInput& in) const;
    std::vector<std::string> validate(const NordicProjectAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
