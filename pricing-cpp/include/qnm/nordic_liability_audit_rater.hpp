// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability audit inputs as supplied by the quoting front ends.
struct NordicLiabilityAuditInput {
    std::string audit_no{};
    std::string liability_ref{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    std::string contact_email{};
    double gross_weight_kg{};
    double tax_amount{};
    double deductible_amount{};
    int quantity{};
};

/// NordicLiabilityAuditRater enriches nordic liability audit for sanction screening.
class NordicLiabilityAuditRater {
public:
    explicit NordicLiabilityAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityAuditInput& in) const;
    double rateLevyForPeril(const NordicLiabilityAuditInput& in) const;
    double rateLoadingForTerm(const NordicLiabilityAuditInput& in) const;
    double rateLoadingByClass(const NordicLiabilityAuditInput& in) const;
    double rateLoadingByRoute(const NordicLiabilityAuditInput& in) const;
    double rateCommission(const NordicLiabilityAuditInput& in) const;
    double rateExcessForPeril(const NordicLiabilityAuditInput& in) const;
    double rateBrokerage(const NordicLiabilityAuditInput& in) const;
    double rateReserveByRoute(const NordicLiabilityAuditInput& in) const;
    double rateCommissionByAge(const NordicLiabilityAuditInput& in) const;
    double rateCommissionForTerm(const NordicLiabilityAuditInput& in) const;
    double rateLoading(const NordicLiabilityAuditInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
