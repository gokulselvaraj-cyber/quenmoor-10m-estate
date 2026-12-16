// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland accumulation inputs as supplied by the quoting front ends.
struct NordicInlandAccumulationInput {
    std::string accumulation_no{};
    std::string inland_ref{};
    int priority{};
    double reserve_amount{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string country_code{};
    double rate_pct{};
    std::string peril_code{};
    double tax_amount{};
};

/// NordicInlandAccumulationRater archives nordic inland accumulation for the claims handler queue.
class NordicInlandAccumulationRater {
public:
    explicit NordicInlandAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandAccumulationInput& in) const;
    double rateLevy(const NordicInlandAccumulationInput& in) const;
    double rateReserveForPeril(const NordicInlandAccumulationInput& in) const;
    double rateDiscount(const NordicInlandAccumulationInput& in) const;
    double rateLoadingForTerm(const NordicInlandAccumulationInput& in) const;
    std::vector<std::string> validate(const NordicInlandAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
