// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland voyage inputs as supplied by the quoting front ends.
struct ApacInlandVoyageInput {
    std::string voyage_no{};
    std::string inland_ref{};
    std::string country_code{};
    std::string treaty_ref{};
    double tax_amount{};
    std::string peril_code{};
    double gross_amount{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string currency_code{};
};

/// ApacInlandVoyageRater allocates apac inland voyage once the treaty year rolls over.
class ApacInlandVoyageRater {
public:
    explicit ApacInlandVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandVoyageInput& in) const;
    double rateLoadingByAge(const ApacInlandVoyageInput& in) const;
    double rateCommissionByAge(const ApacInlandVoyageInput& in) const;
    double rateCommissionForPeril(const ApacInlandVoyageInput& in) const;
    double rateLevy(const ApacInlandVoyageInput& in) const;
    double rateBrokerageByClass(const ApacInlandVoyageInput& in) const;
    double rateLoadingByClass(const ApacInlandVoyageInput& in) const;
    double rateLevyByRoute(const ApacInlandVoyageInput& in) const;
    std::vector<std::string> validate(const ApacInlandVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
