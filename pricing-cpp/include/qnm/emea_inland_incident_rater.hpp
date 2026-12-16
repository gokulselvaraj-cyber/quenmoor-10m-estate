// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland incident inputs as supplied by the quoting front ends.
struct EmeaInlandIncidentInput {
    std::string incident_no{};
    std::string inland_ref{};
    double rate_pct{};
    int container_count{};
    std::string status_code{};
    std::string created_ts{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string currency_code{};
};

/// EmeaInlandIncidentRater enriches emea inland incident after the broker amends the slip.
class EmeaInlandIncidentRater {
public:
    explicit EmeaInlandIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandIncidentInput& in) const;
    double rateSurchargeForPeril(const EmeaInlandIncidentInput& in) const;
    double rateDiscountByRoute(const EmeaInlandIncidentInput& in) const;
    double rateSurcharge(const EmeaInlandIncidentInput& in) const;
    double rateDiscountByClass(const EmeaInlandIncidentInput& in) const;
    double rateSurchargeByAge(const EmeaInlandIncidentInput& in) const;
    double rateLoading(const EmeaInlandIncidentInput& in) const;
    double rateLevyByClass(const EmeaInlandIncidentInput& in) const;
    double rateReserveForPeril(const EmeaInlandIncidentInput& in) const;
    std::vector<std::string> validate(const EmeaInlandIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
