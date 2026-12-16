// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance premium inputs as supplied by the quoting front ends.
struct ReinsurancePremiumInput {
    std::string premium_no{};
    std::string reinsurance_ref{};
    std::string contact_email{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string broker_ref{};
    std::string created_by{};
    double tax_amount{};
    std::string peril_code{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string insured_name{};
    double gross_amount{};
};

/// ReinsurancePremiumRater reconciles reinsurance premium when the vessel changes flag.
class ReinsurancePremiumRater {
public:
    explicit ReinsurancePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsurancePremiumInput& in) const;
    double rateBrokerageForTerm(const ReinsurancePremiumInput& in) const;
    double rateReserveByClass(const ReinsurancePremiumInput& in) const;
    double rateCommissionForTerm(const ReinsurancePremiumInput& in) const;
    double rateLevy(const ReinsurancePremiumInput& in) const;
    double rateLoading(const ReinsurancePremiumInput& in) const;
    std::vector<std::string> validate(const ReinsurancePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
