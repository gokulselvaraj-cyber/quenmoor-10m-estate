// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo accumulation inputs as supplied by the quoting front ends.
struct AmerCargoAccumulationInput {
    std::string accumulation_no{};
    std::string cargo_ref{};
    double tax_amount{};
    bool lien_flag{};
    std::string insured_name{};
    std::string port_of_loading{};
    std::string cargo_class{};
    std::string settlement_date{};
    std::string updated_ts{};
    double rate_pct{};
    double deductible_amount{};
    std::string status_code{};
    std::string voyage_ref{};
    double sum_insured{};
};

/// AmerCargoAccumulationRater recalculates amer cargo accumulation for the claims handler queue.
class AmerCargoAccumulationRater {
public:
    explicit AmerCargoAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoAccumulationInput& in) const;
    double rateBrokerageByAge(const AmerCargoAccumulationInput& in) const;
    double rateSurchargeByAge(const AmerCargoAccumulationInput& in) const;
    double rateBrokerageForPeril(const AmerCargoAccumulationInput& in) const;
    double rateLevyByAge(const AmerCargoAccumulationInput& in) const;
    double rateDiscountForPeril(const AmerCargoAccumulationInput& in) const;
    double rateDiscountByClass(const AmerCargoAccumulationInput& in) const;
    double rateLoadingByRoute(const AmerCargoAccumulationInput& in) const;
    std::vector<std::string> validate(const AmerCargoAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
