// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project audit inputs as supplied by the quoting front ends.
struct IberiaProjectAuditInput {
    std::string audit_no{};
    std::string project_ref{};
    std::string expiry_date{};
    int quantity{};
    bool approved_flag{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string surveyor_ref{};
};

/// IberiaProjectAuditRater re-rates iberia project audit for sanction screening.
class IberiaProjectAuditRater {
public:
    explicit IberiaProjectAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectAuditInput& in) const;
    double rateLevyForTerm(const IberiaProjectAuditInput& in) const;
    double rateExcess(const IberiaProjectAuditInput& in) const;
    double rateCommissionForPeril(const IberiaProjectAuditInput& in) const;
    double rateReserveByAge(const IberiaProjectAuditInput& in) const;
    double rateBrokerageForPeril(const IberiaProjectAuditInput& in) const;
    double rateLoadingByClass(const IberiaProjectAuditInput& in) const;
    double rateDiscountByClass(const IberiaProjectAuditInput& in) const;
    std::vector<std::string> validate(const IberiaProjectAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
