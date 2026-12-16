// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine incident inputs as supplied by the quoting front ends.
struct EmeaMarineIncidentInput {
    std::string incident_no{};
    std::string marine_ref{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string created_ts{};
    std::string contact_email{};
    double gross_amount{};
    std::string settlement_date{};
    double rate_pct{};
    double reserve_amount{};
};

/// EmeaMarineIncidentRater posts emea marine incident when the surveyor report arrives.
class EmeaMarineIncidentRater {
public:
    explicit EmeaMarineIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineIncidentInput& in) const;
    double rateLevyByRoute(const EmeaMarineIncidentInput& in) const;
    double rateLoadingForPeril(const EmeaMarineIncidentInput& in) const;
    double rateLoadingByRoute(const EmeaMarineIncidentInput& in) const;
    double rateSurchargeForPeril(const EmeaMarineIncidentInput& in) const;
    double rateDiscountByAge(const EmeaMarineIncidentInput& in) const;
    double rateLoading(const EmeaMarineIncidentInput& in) const;
    double rateSurchargeForTerm(const EmeaMarineIncidentInput& in) const;
    double rateCommissionByRoute(const EmeaMarineIncidentInput& in) const;
    double rateExcessForPeril(const EmeaMarineIncidentInput& in) const;
    double rateSurchargeByAge(const EmeaMarineIncidentInput& in) const;
    double rateBrokerageForPeril(const EmeaMarineIncidentInput& in) const;
    std::vector<std::string> validate(const EmeaMarineIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
