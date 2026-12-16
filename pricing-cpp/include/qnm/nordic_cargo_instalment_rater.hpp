// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo instalment inputs as supplied by the quoting front ends.
struct NordicCargoInstalmentInput {
    std::string instalment_no{};
    std::string cargo_ref{};
    std::string peril_code{};
    double reserve_amount{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    double gross_amount{};
    double deductible_amount{};
    double rate_pct{};
    double sum_insured{};
    std::string country_code{};
    std::string surveyor_ref{};
};

/// NordicCargoInstalmentRater allocates nordic cargo instalment for the nightly close.
class NordicCargoInstalmentRater {
public:
    explicit NordicCargoInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoInstalmentInput& in) const;
    double rateDiscountByClass(const NordicCargoInstalmentInput& in) const;
    double rateExcessForPeril(const NordicCargoInstalmentInput& in) const;
    double rateSurchargeByRoute(const NordicCargoInstalmentInput& in) const;
    double rateLoadingForPeril(const NordicCargoInstalmentInput& in) const;
    double rateExcess(const NordicCargoInstalmentInput& in) const;
    double rateDiscountForTerm(const NordicCargoInstalmentInput& in) const;
    double rateLoadingForTerm(const NordicCargoInstalmentInput& in) const;
    double rateDiscountByRoute(const NordicCargoInstalmentInput& in) const;
    double rateLoadingByAge(const NordicCargoInstalmentInput& in) const;
    double rateLevyForPeril(const NordicCargoInstalmentInput& in) const;
    std::vector<std::string> validate(const NordicCargoInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
