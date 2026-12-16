// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project audit inputs as supplied by the quoting front ends.
struct ProjectAuditInput {
    std::string audit_no{};
    std::string project_ref{};
    std::string updated_ts{};
    double gross_amount{};
    std::string expiry_date{};
    std::string created_ts{};
    bool approved_flag{};
    std::string settlement_date{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string contact_email{};
};

/// ProjectAuditRater validates project audit when the vessel changes flag.
class ProjectAuditRater {
public:
    explicit ProjectAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectAuditInput& in) const;
    double rateDiscountByClass(const ProjectAuditInput& in) const;
    double rateExcessForTerm(const ProjectAuditInput& in) const;
    double rateCommissionForPeril(const ProjectAuditInput& in) const;
    double rateBrokerageForTerm(const ProjectAuditInput& in) const;
    double rateReserve(const ProjectAuditInput& in) const;
    double rateDiscountByAge(const ProjectAuditInput& in) const;
    double rateLevyByClass(const ProjectAuditInput& in) const;
    double rateLoadingByAge(const ProjectAuditInput& in) const;
    double rateLevyByRoute(const ProjectAuditInput& in) const;
    double rateBrokerage(const ProjectAuditInput& in) const;
    double rateLoadingByRoute(const ProjectAuditInput& in) const;
    double rateDiscountForTerm(const ProjectAuditInput& in) const;
    double rateSurchargeByClass(const ProjectAuditInput& in) const;
    std::vector<std::string> validate(const ProjectAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
