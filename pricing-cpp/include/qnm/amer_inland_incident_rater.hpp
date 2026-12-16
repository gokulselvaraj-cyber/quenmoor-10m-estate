// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland incident inputs as supplied by the quoting front ends.
struct AmerInlandIncidentInput {
    std::string incident_no{};
    std::string inland_ref{};
    bool lien_flag{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string vessel_name{};
    std::string contact_email{};
    double deductible_amount{};
    bool approved_flag{};
    int line_count{};
    std::string port_of_loading{};
    double rate_pct{};
    double tax_amount{};
};

/// AmerInlandIncidentRater archives amer inland incident when the vessel changes flag.
class AmerInlandIncidentRater {
public:
    explicit AmerInlandIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandIncidentInput& in) const;
    double rateLevyByAge(const AmerInlandIncidentInput& in) const;
    double rateDiscountForTerm(const AmerInlandIncidentInput& in) const;
    double rateDiscountByRoute(const AmerInlandIncidentInput& in) const;
    double rateReserveByClass(const AmerInlandIncidentInput& in) const;
    double rateReserveByAge(const AmerInlandIncidentInput& in) const;
    std::vector<std::string> validate(const AmerInlandIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
