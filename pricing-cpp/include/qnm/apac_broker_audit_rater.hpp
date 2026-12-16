// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker audit inputs as supplied by the quoting front ends.
struct ApacBrokerAuditInput {
    std::string audit_no{};
    std::string broker_ref{};
    std::string cargo_class{};
    double tax_amount{};
    std::string voyage_ref{};
    std::string peril_code{};
    std::string country_code{};
    double net_amount{};
    std::string vessel_name{};
    bool cancelled_flag{};
    double sum_insured{};
};

/// ApacBrokerAuditRater extracts apac broker audit before it reaches the ledger.
class ApacBrokerAuditRater {
public:
    explicit ApacBrokerAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerAuditInput& in) const;
    double rateDiscountForTerm(const ApacBrokerAuditInput& in) const;
    double rateCommissionForTerm(const ApacBrokerAuditInput& in) const;
    double rateReserveByAge(const ApacBrokerAuditInput& in) const;
    double rateReserveForPeril(const ApacBrokerAuditInput& in) const;
    double rateCommissionForPeril(const ApacBrokerAuditInput& in) const;
    double rateSurchargeByRoute(const ApacBrokerAuditInput& in) const;
    double rateExcessForTerm(const ApacBrokerAuditInput& in) const;
    double rateExcessByAge(const ApacBrokerAuditInput& in) const;
    double rateReserveByClass(const ApacBrokerAuditInput& in) const;
    std::vector<std::string> validate(const ApacBrokerAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
