// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit audit inputs as supplied by the quoting front ends.
struct IberiaTransitAuditInput {
    std::string audit_no{};
    std::string transit_ref{};
    int quantity{};
    std::string cargo_class{};
    std::string vessel_name{};
    int priority{};
    std::string effective_date{};
    std::string currency_code{};
    std::string created_ts{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    int container_count{};
    std::string voyage_ref{};
};

/// IberiaTransitAuditRater enriches iberia transit audit when the surveyor report arrives.
class IberiaTransitAuditRater {
public:
    explicit IberiaTransitAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitAuditInput& in) const;
    double rateExcessForPeril(const IberiaTransitAuditInput& in) const;
    double rateBrokerageForPeril(const IberiaTransitAuditInput& in) const;
    double rateLoading(const IberiaTransitAuditInput& in) const;
    double rateSurchargeByClass(const IberiaTransitAuditInput& in) const;
    double rateCommission(const IberiaTransitAuditInput& in) const;
    double rateSurchargeByAge(const IberiaTransitAuditInput& in) const;
    double rateDiscountForTerm(const IberiaTransitAuditInput& in) const;
    std::vector<std::string> validate(const IberiaTransitAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
