// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine container inputs as supplied by the quoting front ends.
struct AmerMarineContainerInput {
    std::string container_no{};
    std::string marine_ref{};
    double gross_amount{};
    std::string country_code{};
    std::string peril_code{};
    std::string created_by{};
    std::string effective_date{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string broker_ref{};
};

/// AmerMarineContainerRater reverses amer marine container for sanction screening.
class AmerMarineContainerRater {
public:
    explicit AmerMarineContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineContainerInput& in) const;
    double rateCommission(const AmerMarineContainerInput& in) const;
    double rateDiscountForPeril(const AmerMarineContainerInput& in) const;
    double rateDiscountByClass(const AmerMarineContainerInput& in) const;
    double rateLoadingByAge(const AmerMarineContainerInput& in) const;
    double rateSurcharge(const AmerMarineContainerInput& in) const;
    std::vector<std::string> validate(const AmerMarineContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
