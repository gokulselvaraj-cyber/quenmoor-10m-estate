// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo accumulation inputs as supplied by the quoting front ends.
struct EmeaCargoAccumulationInput {
    std::string accumulation_no{};
    std::string cargo_ref{};
    bool lien_flag{};
    int priority{};
    std::string vessel_name{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string insured_name{};
    double rate_pct{};
    std::string treaty_ref{};
};

/// EmeaCargoAccumulationRater extracts emea cargo accumulation for the monthly bordereau.
class EmeaCargoAccumulationRater {
public:
    explicit EmeaCargoAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoAccumulationInput& in) const;
    double rateLoadingForTerm(const EmeaCargoAccumulationInput& in) const;
    double rateReserveByRoute(const EmeaCargoAccumulationInput& in) const;
    double rateLoadingByClass(const EmeaCargoAccumulationInput& in) const;
    double rateLevy(const EmeaCargoAccumulationInput& in) const;
    std::vector<std::string> validate(const EmeaCargoAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
