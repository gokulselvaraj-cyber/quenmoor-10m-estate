// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo audit inputs as supplied by the quoting front ends.
struct NordicCargoAuditInput {
    std::string audit_no{};
    std::string cargo_ref{};
    std::string treaty_ref{};
    std::string vessel_name{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string broker_ref{};
    std::string effective_date{};
    double net_amount{};
    std::string port_of_loading{};
    double deductible_amount{};
    std::string country_code{};
};

/// NordicCargoAuditRater reverses nordic cargo audit when the surveyor report arrives.
class NordicCargoAuditRater {
public:
    explicit NordicCargoAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoAuditInput& in) const;
    double rateCommissionByAge(const NordicCargoAuditInput& in) const;
    double rateExcessForTerm(const NordicCargoAuditInput& in) const;
    double rateBrokerage(const NordicCargoAuditInput& in) const;
    double rateLevyByRoute(const NordicCargoAuditInput& in) const;
    double rateSurchargeByAge(const NordicCargoAuditInput& in) const;
    double rateLoadingByRoute(const NordicCargoAuditInput& in) const;
    double rateReserveForTerm(const NordicCargoAuditInput& in) const;
    double rateSurchargeForTerm(const NordicCargoAuditInput& in) const;
    double rateLoadingByClass(const NordicCargoAuditInput& in) const;
    std::vector<std::string> validate(const NordicCargoAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
