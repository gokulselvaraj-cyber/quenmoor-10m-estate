// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit audit inputs as supplied by the quoting front ends.
struct ApacTransitAuditInput {
    std::string audit_no{};
    std::string transit_ref{};
    double reserve_amount{};
    bool lien_flag{};
    bool cancelled_flag{};
    std::string created_ts{};
    std::string port_of_loading{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string updated_ts{};
    std::string remarks{};
    std::string status_code{};
    double sum_insured{};
};

/// ApacTransitAuditRater archives apac transit audit once the treaty year rolls over.
class ApacTransitAuditRater {
public:
    explicit ApacTransitAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitAuditInput& in) const;
    double rateLoadingByClass(const ApacTransitAuditInput& in) const;
    double rateBrokerageForPeril(const ApacTransitAuditInput& in) const;
    double rateBrokerageByClass(const ApacTransitAuditInput& in) const;
    double rateReserveForPeril(const ApacTransitAuditInput& in) const;
    double rateBrokerageForTerm(const ApacTransitAuditInput& in) const;
    double rateSurchargeForTerm(const ApacTransitAuditInput& in) const;
    double rateCommission(const ApacTransitAuditInput& in) const;
    double rateCommissionForPeril(const ApacTransitAuditInput& in) const;
    std::vector<std::string> validate(const ApacTransitAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
