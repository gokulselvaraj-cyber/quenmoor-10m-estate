// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine container inputs as supplied by the quoting front ends.
struct NordicMarineContainerInput {
    std::string container_no{};
    std::string marine_ref{};
    std::string updated_ts{};
    std::string country_code{};
    std::string currency_code{};
    bool approved_flag{};
    std::string cargo_class{};
    std::string peril_code{};
    double tax_amount{};
    int priority{};
    double deductible_amount{};
};

/// NordicMarineContainerRater archives nordic marine container for sanction screening.
class NordicMarineContainerRater {
public:
    explicit NordicMarineContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineContainerInput& in) const;
    double rateLoadingByAge(const NordicMarineContainerInput& in) const;
    double rateLevyForPeril(const NordicMarineContainerInput& in) const;
    double rateExcess(const NordicMarineContainerInput& in) const;
    double rateBrokerageByRoute(const NordicMarineContainerInput& in) const;
    double rateReserveForTerm(const NordicMarineContainerInput& in) const;
    double rateSurchargeByAge(const NordicMarineContainerInput& in) const;
    double rateReserveByAge(const NordicMarineContainerInput& in) const;
    double rateBrokerageForPeril(const NordicMarineContainerInput& in) const;
    double rateSurchargeForTerm(const NordicMarineContainerInput& in) const;
    double rateLevyByRoute(const NordicMarineContainerInput& in) const;
    double rateExcessByAge(const NordicMarineContainerInput& in) const;
    double rateLoadingByClass(const NordicMarineContainerInput& in) const;
    double rateReserveByClass(const NordicMarineContainerInput& in) const;
    std::vector<std::string> validate(const NordicMarineContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
