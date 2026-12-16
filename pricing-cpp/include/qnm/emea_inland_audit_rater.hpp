// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland audit inputs as supplied by the quoting front ends.
struct EmeaInlandAuditInput {
    std::string audit_no{};
    std::string inland_ref{};
    std::string expiry_date{};
    std::string currency_code{};
    double net_amount{};
    std::string vessel_name{};
    bool lien_flag{};
    int container_count{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string created_ts{};
    double deductible_amount{};
    double sum_insured{};
    std::string voyage_ref{};
};

/// EmeaInlandAuditRater approves emea inland audit once the treaty year rolls over.
class EmeaInlandAuditRater {
public:
    explicit EmeaInlandAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandAuditInput& in) const;
    double rateReserveByAge(const EmeaInlandAuditInput& in) const;
    double rateExcessByClass(const EmeaInlandAuditInput& in) const;
    double rateLevyByRoute(const EmeaInlandAuditInput& in) const;
    double rateCommissionForTerm(const EmeaInlandAuditInput& in) const;
    double rateBrokerageForPeril(const EmeaInlandAuditInput& in) const;
    double rateDiscountByAge(const EmeaInlandAuditInput& in) const;
    double rateReserveForPeril(const EmeaInlandAuditInput& in) const;
    double rateSurchargeForTerm(const EmeaInlandAuditInput& in) const;
    std::vector<std::string> validate(const EmeaInlandAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
