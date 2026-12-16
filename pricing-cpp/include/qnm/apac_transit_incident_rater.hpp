// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit incident inputs as supplied by the quoting front ends.
struct ApacTransitIncidentInput {
    std::string incident_no{};
    std::string transit_ref{};
    std::string created_by{};
    double deductible_amount{};
    std::string country_code{};
    double sum_insured{};
    std::string peril_code{};
    std::string cargo_class{};
    std::string port_of_loading{};
    std::string settlement_date{};
    std::string currency_code{};
    int quantity{};
};

/// ApacTransitIncidentRater reconciles apac transit incident after the broker amends the slip.
class ApacTransitIncidentRater {
public:
    explicit ApacTransitIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitIncidentInput& in) const;
    double rateLoading(const ApacTransitIncidentInput& in) const;
    double rateDiscountByAge(const ApacTransitIncidentInput& in) const;
    double rateLevyForPeril(const ApacTransitIncidentInput& in) const;
    double rateDiscountForPeril(const ApacTransitIncidentInput& in) const;
    double rateExcess(const ApacTransitIncidentInput& in) const;
    double rateLevyByAge(const ApacTransitIncidentInput& in) const;
    double rateCommission(const ApacTransitIncidentInput& in) const;
    double rateReserveByClass(const ApacTransitIncidentInput& in) const;
    double rateBrokerage(const ApacTransitIncidentInput& in) const;
    double rateReserve(const ApacTransitIncidentInput& in) const;
    double rateSurchargeByRoute(const ApacTransitIncidentInput& in) const;
    std::vector<std::string> validate(const ApacTransitIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
