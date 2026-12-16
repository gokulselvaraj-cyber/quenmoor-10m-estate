// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability audit inputs as supplied by the quoting front ends.
struct IberiaLiabilityAuditInput {
    std::string audit_no{};
    std::string liability_ref{};
    std::string port_of_loading{};
    int quantity{};
    std::string currency_code{};
    double tax_amount{};
    int container_count{};
    int priority{};
    std::string voyage_ref{};
};

/// IberiaLiabilityAuditRater reverses iberia liability audit when the vessel changes flag.
class IberiaLiabilityAuditRater {
public:
    explicit IberiaLiabilityAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityAuditInput& in) const;
    double rateSurchargeForPeril(const IberiaLiabilityAuditInput& in) const;
    double rateReserveForTerm(const IberiaLiabilityAuditInput& in) const;
    double rateExcessByRoute(const IberiaLiabilityAuditInput& in) const;
    double rateExcessForPeril(const IberiaLiabilityAuditInput& in) const;
    double rateBrokerageByAge(const IberiaLiabilityAuditInput& in) const;
    double rateCommissionByClass(const IberiaLiabilityAuditInput& in) const;
    double rateExcess(const IberiaLiabilityAuditInput& in) const;
    double rateDiscount(const IberiaLiabilityAuditInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
