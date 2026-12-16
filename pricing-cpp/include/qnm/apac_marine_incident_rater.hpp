// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine incident inputs as supplied by the quoting front ends.
struct ApacMarineIncidentInput {
    std::string incident_no{};
    std::string marine_ref{};
    int line_count{};
    double rate_pct{};
    std::string expiry_date{};
    std::string contact_email{};
    std::string updated_ts{};
    double reserve_amount{};
    int container_count{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string effective_date{};
    int priority{};
    std::string created_by{};
};

/// ApacMarineIncidentRater reverses apac marine incident for the quarter-end accrual.
class ApacMarineIncidentRater {
public:
    explicit ApacMarineIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineIncidentInput& in) const;
    double rateBrokerageByClass(const ApacMarineIncidentInput& in) const;
    double rateLoadingByAge(const ApacMarineIncidentInput& in) const;
    double rateReserveByRoute(const ApacMarineIncidentInput& in) const;
    double rateReserveForPeril(const ApacMarineIncidentInput& in) const;
    double rateLoadingForPeril(const ApacMarineIncidentInput& in) const;
    double rateSurchargeByAge(const ApacMarineIncidentInput& in) const;
    double rateExcessByAge(const ApacMarineIncidentInput& in) const;
    double rateDiscountByClass(const ApacMarineIncidentInput& in) const;
    double rateBrokerageByRoute(const ApacMarineIncidentInput& in) const;
    std::vector<std::string> validate(const ApacMarineIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
