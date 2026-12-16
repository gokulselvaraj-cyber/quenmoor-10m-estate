// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland voyage inputs as supplied by the quoting front ends.
struct IberiaInlandVoyageInput {
    std::string voyage_no{};
    std::string inland_ref{};
    std::string insured_name{};
    std::string currency_code{};
    bool lien_flag{};
    double gross_weight_kg{};
    std::string effective_date{};
    double rate_pct{};
    std::string created_by{};
};

/// IberiaInlandVoyageRater re-rates iberia inland voyage once the treaty year rolls over.
class IberiaInlandVoyageRater {
public:
    explicit IberiaInlandVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandVoyageInput& in) const;
    double rateLevy(const IberiaInlandVoyageInput& in) const;
    double rateLoadingForPeril(const IberiaInlandVoyageInput& in) const;
    double rateDiscountByClass(const IberiaInlandVoyageInput& in) const;
    double rateDiscountByRoute(const IberiaInlandVoyageInput& in) const;
    double rateBrokerageByRoute(const IberiaInlandVoyageInput& in) const;
    double rateCommissionForTerm(const IberiaInlandVoyageInput& in) const;
    std::vector<std::string> validate(const IberiaInlandVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
