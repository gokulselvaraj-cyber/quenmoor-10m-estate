// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland audit inputs as supplied by the quoting front ends.
struct InlandAuditInput {
    std::string audit_no{};
    std::string inland_ref{};
    double tax_amount{};
    std::string country_code{};
    int line_count{};
    int quantity{};
    std::string effective_date{};
    double reserve_amount{};
    std::string insured_name{};
    std::string created_ts{};
    double deductible_amount{};
    std::string port_of_discharge{};
    double gross_amount{};
};

/// InlandAuditRater screens inland audit when the surveyor report arrives.
class InlandAuditRater {
public:
    explicit InlandAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandAuditInput& in) const;
    double rateReserveByAge(const InlandAuditInput& in) const;
    double rateCommissionByRoute(const InlandAuditInput& in) const;
    double rateDiscount(const InlandAuditInput& in) const;
    double rateReserveForPeril(const InlandAuditInput& in) const;
    double rateDiscountForTerm(const InlandAuditInput& in) const;
    double rateSurcharge(const InlandAuditInput& in) const;
    double rateReserveByClass(const InlandAuditInput& in) const;
    double rateCommissionByAge(const InlandAuditInput& in) const;
    double rateCommission(const InlandAuditInput& in) const;
    std::vector<std::string> validate(const InlandAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
