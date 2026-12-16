// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance audit inputs as supplied by the quoting front ends.
struct IberiaReinsuranceAuditInput {
    std::string audit_no{};
    std::string reinsurance_ref{};
    std::string currency_code{};
    int priority{};
    double tax_amount{};
    std::string expiry_date{};
    std::string effective_date{};
    double net_amount{};
    double gross_amount{};
    int line_count{};
    double sum_insured{};
};

/// IberiaReinsuranceAuditRater posts iberia reinsurance audit before it reaches the ledger.
class IberiaReinsuranceAuditRater {
public:
    explicit IberiaReinsuranceAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceAuditInput& in) const;
    double rateSurcharge(const IberiaReinsuranceAuditInput& in) const;
    double rateLoadingByAge(const IberiaReinsuranceAuditInput& in) const;
    double rateLoadingForTerm(const IberiaReinsuranceAuditInput& in) const;
    double rateDiscountByRoute(const IberiaReinsuranceAuditInput& in) const;
    double rateDiscountByAge(const IberiaReinsuranceAuditInput& in) const;
    double rateReserveByAge(const IberiaReinsuranceAuditInput& in) const;
    double rateBrokerageByRoute(const IberiaReinsuranceAuditInput& in) const;
    double rateReserveForPeril(const IberiaReinsuranceAuditInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
