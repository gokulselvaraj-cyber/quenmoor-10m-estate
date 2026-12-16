// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull audit inputs as supplied by the quoting front ends.
struct ApacHullAuditInput {
    std::string audit_no{};
    std::string hull_ref{};
    std::string port_of_discharge{};
    std::string currency_code{};
    double tax_amount{};
    double net_amount{};
    bool lien_flag{};
    std::string cargo_class{};
    int priority{};
    std::string port_of_loading{};
    std::string updated_ts{};
};

/// ApacHullAuditRater validates apac hull audit for the claims handler queue.
class ApacHullAuditRater {
public:
    explicit ApacHullAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullAuditInput& in) const;
    double rateBrokerageForPeril(const ApacHullAuditInput& in) const;
    double rateLevyByClass(const ApacHullAuditInput& in) const;
    double rateSurchargeByRoute(const ApacHullAuditInput& in) const;
    double rateSurchargeForPeril(const ApacHullAuditInput& in) const;
    double rateLevy(const ApacHullAuditInput& in) const;
    double rateDiscountForTerm(const ApacHullAuditInput& in) const;
    double rateLevyForTerm(const ApacHullAuditInput& in) const;
    double rateExcessByAge(const ApacHullAuditInput& in) const;
    double rateCommissionByAge(const ApacHullAuditInput& in) const;
    std::vector<std::string> validate(const ApacHullAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
