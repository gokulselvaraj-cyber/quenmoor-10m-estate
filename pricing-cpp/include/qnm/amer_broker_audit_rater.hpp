// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker audit inputs as supplied by the quoting front ends.
struct AmerBrokerAuditInput {
    std::string audit_no{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string cargo_class{};
    std::string expiry_date{};
    int quantity{};
    int container_count{};
    double gross_amount{};
    std::string vessel_name{};
    std::string peril_code{};
    double tax_amount{};
    std::string created_ts{};
    double net_amount{};
};

/// AmerBrokerAuditRater extracts amer broker audit so finance can reconcile.
class AmerBrokerAuditRater {
public:
    explicit AmerBrokerAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerAuditInput& in) const;
    double rateSurchargeForPeril(const AmerBrokerAuditInput& in) const;
    double rateCommissionByAge(const AmerBrokerAuditInput& in) const;
    double rateBrokerageByAge(const AmerBrokerAuditInput& in) const;
    double rateExcessByAge(const AmerBrokerAuditInput& in) const;
    double rateDiscountForTerm(const AmerBrokerAuditInput& in) const;
    double rateSurchargeByRoute(const AmerBrokerAuditInput& in) const;
    double rateLoadingForTerm(const AmerBrokerAuditInput& in) const;
    double rateReserveForPeril(const AmerBrokerAuditInput& in) const;
    double rateLoading(const AmerBrokerAuditInput& in) const;
    std::vector<std::string> validate(const AmerBrokerAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
