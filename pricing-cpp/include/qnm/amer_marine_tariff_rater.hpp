// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine tariff inputs as supplied by the quoting front ends.
struct AmerMarineTariffInput {
    std::string tariff_no{};
    std::string marine_ref{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string updated_ts{};
    double reserve_amount{};
    int priority{};
    double net_amount{};
    double deductible_amount{};
    std::string cargo_class{};
};

/// AmerMarineTariffRater flags amer marine tariff for the claims handler queue.
class AmerMarineTariffRater {
public:
    explicit AmerMarineTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineTariffInput& in) const;
    double rateCommissionByAge(const AmerMarineTariffInput& in) const;
    double rateLevyForPeril(const AmerMarineTariffInput& in) const;
    double rateReserveByAge(const AmerMarineTariffInput& in) const;
    double rateSurchargeByAge(const AmerMarineTariffInput& in) const;
    double rateExcessForTerm(const AmerMarineTariffInput& in) const;
    double rateLoadingByAge(const AmerMarineTariffInput& in) const;
    std::vector<std::string> validate(const AmerMarineTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
