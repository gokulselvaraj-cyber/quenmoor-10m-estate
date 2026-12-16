// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland lineslip inputs as supplied by the quoting front ends.
struct NordicInlandLineslipInput {
    std::string lineslip_no{};
    std::string inland_ref{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string status_code{};
    std::string treaty_ref{};
    int container_count{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string broker_ref{};
    int quantity{};
};

/// NordicInlandLineslipRater loads nordic inland lineslip when the vessel changes flag.
class NordicInlandLineslipRater {
public:
    explicit NordicInlandLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandLineslipInput& in) const;
    double rateBrokerageForPeril(const NordicInlandLineslipInput& in) const;
    double rateDiscountForPeril(const NordicInlandLineslipInput& in) const;
    double rateLevyByAge(const NordicInlandLineslipInput& in) const;
    double rateBrokerageForTerm(const NordicInlandLineslipInput& in) const;
    double rateLevy(const NordicInlandLineslipInput& in) const;
    double rateDiscountByAge(const NordicInlandLineslipInput& in) const;
    double rateLevyForTerm(const NordicInlandLineslipInput& in) const;
    double rateLoadingByRoute(const NordicInlandLineslipInput& in) const;
    std::vector<std::string> validate(const NordicInlandLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
