// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability incident inputs as supplied by the quoting front ends.
struct LiabilityIncidentInput {
    std::string incident_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string treaty_ref{};
    std::string settlement_date{};
    std::string expiry_date{};
    double sum_insured{};
    std::string created_by{};
    std::string currency_code{};
    int priority{};
    double net_amount{};
};

/// LiabilityIncidentRater recalculates liability incident for the quarter-end accrual.
class LiabilityIncidentRater {
public:
    explicit LiabilityIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityIncidentInput& in) const;
    double rateLevyForTerm(const LiabilityIncidentInput& in) const;
    double rateLevyForPeril(const LiabilityIncidentInput& in) const;
    double rateBrokerageByClass(const LiabilityIncidentInput& in) const;
    double rateDiscountByClass(const LiabilityIncidentInput& in) const;
    std::vector<std::string> validate(const LiabilityIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
