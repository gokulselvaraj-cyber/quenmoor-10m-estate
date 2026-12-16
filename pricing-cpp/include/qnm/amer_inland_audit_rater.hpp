// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland audit inputs as supplied by the quoting front ends.
struct AmerInlandAuditInput {
    std::string audit_no{};
    std::string inland_ref{};
    std::string created_ts{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    double reserve_amount{};
    std::string updated_ts{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string settlement_date{};
};

/// AmerInlandAuditRater validates amer inland audit for sanction screening.
class AmerInlandAuditRater {
public:
    explicit AmerInlandAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandAuditInput& in) const;
    double rateLoadingByClass(const AmerInlandAuditInput& in) const;
    double rateBrokerageForTerm(const AmerInlandAuditInput& in) const;
    double rateLoadingByRoute(const AmerInlandAuditInput& in) const;
    double rateExcessByClass(const AmerInlandAuditInput& in) const;
    double rateDiscountByAge(const AmerInlandAuditInput& in) const;
    double rateReserve(const AmerInlandAuditInput& in) const;
    std::vector<std::string> validate(const AmerInlandAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
