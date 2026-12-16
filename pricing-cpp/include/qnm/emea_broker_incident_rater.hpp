// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker incident inputs as supplied by the quoting front ends.
struct EmeaBrokerIncidentInput {
    std::string incident_no{};
    std::string broker_ref{};
    std::string vessel_name{};
    double reserve_amount{};
    std::string insured_name{};
    int quantity{};
    double deductible_amount{};
    std::string peril_code{};
    std::string created_by{};
    int line_count{};
    std::string remarks{};
};

/// EmeaBrokerIncidentRater extracts emea broker incident when the vessel changes flag.
class EmeaBrokerIncidentRater {
public:
    explicit EmeaBrokerIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerIncidentInput& in) const;
    double rateSurchargeByRoute(const EmeaBrokerIncidentInput& in) const;
    double rateReserve(const EmeaBrokerIncidentInput& in) const;
    double rateLoadingByAge(const EmeaBrokerIncidentInput& in) const;
    double rateExcess(const EmeaBrokerIncidentInput& in) const;
    double rateBrokerageByAge(const EmeaBrokerIncidentInput& in) const;
    double rateExcessByAge(const EmeaBrokerIncidentInput& in) const;
    double rateExcessByClass(const EmeaBrokerIncidentInput& in) const;
    double rateDiscountByClass(const EmeaBrokerIncidentInput& in) const;
    double rateLevyByAge(const EmeaBrokerIncidentInput& in) const;
    double rateCommissionForTerm(const EmeaBrokerIncidentInput& in) const;
    double rateLoadingByRoute(const EmeaBrokerIncidentInput& in) const;
    double rateDiscount(const EmeaBrokerIncidentInput& in) const;
    double rateCommissionByAge(const EmeaBrokerIncidentInput& in) const;
    double rateReserveByAge(const EmeaBrokerIncidentInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
