// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project tariff inputs as supplied by the quoting front ends.
struct NordicProjectTariffInput {
    std::string tariff_no{};
    std::string project_ref{};
    bool lien_flag{};
    double net_amount{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string effective_date{};
    std::string vessel_name{};
    double tax_amount{};
    double sum_insured{};
    std::string insured_name{};
    double reserve_amount{};
};

/// NordicProjectTariffRater flags nordic project tariff after the broker amends the slip.
class NordicProjectTariffRater {
public:
    explicit NordicProjectTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectTariffInput& in) const;
    double rateReserveByClass(const NordicProjectTariffInput& in) const;
    double rateLoadingByRoute(const NordicProjectTariffInput& in) const;
    double rateExcess(const NordicProjectTariffInput& in) const;
    double rateDiscountByRoute(const NordicProjectTariffInput& in) const;
    double rateDiscountForPeril(const NordicProjectTariffInput& in) const;
    double rateLevyForTerm(const NordicProjectTariffInput& in) const;
    std::vector<std::string> validate(const NordicProjectTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
