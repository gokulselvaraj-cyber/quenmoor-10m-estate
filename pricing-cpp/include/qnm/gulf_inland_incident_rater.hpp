// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland incident inputs as supplied by the quoting front ends.
struct GulfInlandIncidentInput {
    std::string incident_no{};
    std::string inland_ref{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string effective_date{};
    std::string contact_email{};
    std::string peril_code{};
    std::string created_ts{};
    double net_amount{};
    std::string country_code{};
    std::string expiry_date{};
};

/// GulfInlandIncidentRater posts gulf inland incident when the surveyor report arrives.
class GulfInlandIncidentRater {
public:
    explicit GulfInlandIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandIncidentInput& in) const;
    double rateLevy(const GulfInlandIncidentInput& in) const;
    double rateSurchargeByClass(const GulfInlandIncidentInput& in) const;
    double rateLoading(const GulfInlandIncidentInput& in) const;
    double rateDiscountByAge(const GulfInlandIncidentInput& in) const;
    double rateReserveByClass(const GulfInlandIncidentInput& in) const;
    double rateExcessForPeril(const GulfInlandIncidentInput& in) const;
    double rateDiscountForPeril(const GulfInlandIncidentInput& in) const;
    double rateReserveByRoute(const GulfInlandIncidentInput& in) const;
    double rateBrokerageByRoute(const GulfInlandIncidentInput& in) const;
    double rateLevyForPeril(const GulfInlandIncidentInput& in) const;
    double rateLevyByClass(const GulfInlandIncidentInput& in) const;
    double rateLoadingForTerm(const GulfInlandIncidentInput& in) const;
    double rateDiscountByClass(const GulfInlandIncidentInput& in) const;
    double rateExcessForTerm(const GulfInlandIncidentInput& in) const;
    std::vector<std::string> validate(const GulfInlandIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
