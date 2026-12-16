// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance premium inputs as supplied by the quoting front ends.
struct GulfReinsurancePremiumInput {
    std::string premium_no{};
    std::string reinsurance_ref{};
    std::string currency_code{};
    std::string updated_ts{};
    int priority{};
    std::string country_code{};
    std::string created_ts{};
    std::string created_by{};
    double sum_insured{};
};

/// GulfReinsurancePremiumRater screens gulf reinsurance premium when the surveyor report arrives.
class GulfReinsurancePremiumRater {
public:
    explicit GulfReinsurancePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsurancePremiumInput& in) const;
    double rateCommission(const GulfReinsurancePremiumInput& in) const;
    double rateLevyForTerm(const GulfReinsurancePremiumInput& in) const;
    double rateExcessForPeril(const GulfReinsurancePremiumInput& in) const;
    double rateSurchargeForTerm(const GulfReinsurancePremiumInput& in) const;
    double rateDiscountForPeril(const GulfReinsurancePremiumInput& in) const;
    double rateLevyForPeril(const GulfReinsurancePremiumInput& in) const;
    std::vector<std::string> validate(const GulfReinsurancePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
