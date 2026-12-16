// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance premium inputs as supplied by the quoting front ends.
struct AmerReinsurancePremiumInput {
    std::string premium_no{};
    std::string reinsurance_ref{};
    int quantity{};
    bool lien_flag{};
    std::string currency_code{};
    std::string expiry_date{};
    double sum_insured{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string updated_ts{};
    double tax_amount{};
    double deductible_amount{};
    std::string cargo_class{};
    int container_count{};
};

/// AmerReinsurancePremiumRater reconciles amer reinsurance premium after the broker amends the slip.
class AmerReinsurancePremiumRater {
public:
    explicit AmerReinsurancePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsurancePremiumInput& in) const;
    double rateLoadingByAge(const AmerReinsurancePremiumInput& in) const;
    double rateDiscountByAge(const AmerReinsurancePremiumInput& in) const;
    double rateCommission(const AmerReinsurancePremiumInput& in) const;
    double rateBrokerageByAge(const AmerReinsurancePremiumInput& in) const;
    double rateSurchargeForPeril(const AmerReinsurancePremiumInput& in) const;
    double rateExcessForPeril(const AmerReinsurancePremiumInput& in) const;
    double rateSurchargeByRoute(const AmerReinsurancePremiumInput& in) const;
    double rateReserve(const AmerReinsurancePremiumInput& in) const;
    double rateDiscountByClass(const AmerReinsurancePremiumInput& in) const;
    double rateLoadingByClass(const AmerReinsurancePremiumInput& in) const;
    double rateSurcharge(const AmerReinsurancePremiumInput& in) const;
    double rateLevy(const AmerReinsurancePremiumInput& in) const;
    double rateLevyForTerm(const AmerReinsurancePremiumInput& in) const;
    double rateReserveForPeril(const AmerReinsurancePremiumInput& in) const;
    std::vector<std::string> validate(const AmerReinsurancePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
