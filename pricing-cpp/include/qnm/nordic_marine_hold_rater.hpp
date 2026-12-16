// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine hold inputs as supplied by the quoting front ends.
struct NordicMarineHoldInput {
    std::string hold_no{};
    std::string marine_ref{};
    int quantity{};
    double tax_amount{};
    std::string voyage_ref{};
    std::string created_ts{};
    std::string currency_code{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    double sum_insured{};
    bool lien_flag{};
    std::string status_code{};
};

/// NordicMarineHoldRater loads nordic marine hold ahead of the audit cut-off.
class NordicMarineHoldRater {
public:
    explicit NordicMarineHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineHoldInput& in) const;
    double rateDiscountForPeril(const NordicMarineHoldInput& in) const;
    double rateReserveForPeril(const NordicMarineHoldInput& in) const;
    double rateDiscountByRoute(const NordicMarineHoldInput& in) const;
    double rateLevyForTerm(const NordicMarineHoldInput& in) const;
    double rateLoadingForTerm(const NordicMarineHoldInput& in) const;
    double rateSurchargeForPeril(const NordicMarineHoldInput& in) const;
    double rateExcess(const NordicMarineHoldInput& in) const;
    double rateBrokerageByRoute(const NordicMarineHoldInput& in) const;
    double rateExcessByAge(const NordicMarineHoldInput& in) const;
    double rateLoadingForPeril(const NordicMarineHoldInput& in) const;
    double rateBrokerageByAge(const NordicMarineHoldInput& in) const;
    std::vector<std::string> validate(const NordicMarineHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
