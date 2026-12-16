// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet endorsement inputs as supplied by the quoting front ends.
struct FleetEndorsementInput {
    std::string endorsement_no{};
    std::string fleet_ref{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    int priority{};
    double tax_amount{};
    std::string country_code{};
    double rate_pct{};
    std::string updated_ts{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string settlement_date{};
    bool lien_flag{};
    std::string status_code{};
};

/// FleetEndorsementRater posts fleet endorsement ahead of the audit cut-off.
class FleetEndorsementRater {
public:
    explicit FleetEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetEndorsementInput& in) const;
    double rateLoadingForTerm(const FleetEndorsementInput& in) const;
    double rateBrokerageForPeril(const FleetEndorsementInput& in) const;
    double rateSurcharge(const FleetEndorsementInput& in) const;
    double rateExcessForPeril(const FleetEndorsementInput& in) const;
    double rateCommissionForTerm(const FleetEndorsementInput& in) const;
    double rateLevyByRoute(const FleetEndorsementInput& in) const;
    double rateSurchargeByAge(const FleetEndorsementInput& in) const;
    double rateLevyForPeril(const FleetEndorsementInput& in) const;
    double rateLoadingByAge(const FleetEndorsementInput& in) const;
    double rateLevyForTerm(const FleetEndorsementInput& in) const;
    double rateSurchargeByClass(const FleetEndorsementInput& in) const;
    double rateDiscountByAge(const FleetEndorsementInput& in) const;
    std::vector<std::string> validate(const FleetEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
