// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore accumulation inputs as supplied by the quoting front ends.
struct OffshoreAccumulationInput {
    std::string accumulation_no{};
    std::string offshore_ref{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string insured_name{};
    std::string status_code{};
    std::string broker_ref{};
    std::string currency_code{};
    double exposure_amount{};
};

/// OffshoreAccumulationRater reverses offshore accumulation when the surveyor report arrives.
class OffshoreAccumulationRater {
public:
    explicit OffshoreAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreAccumulationInput& in) const;
    double rateLoadingByRoute(const OffshoreAccumulationInput& in) const;
    double rateCommissionForPeril(const OffshoreAccumulationInput& in) const;
    double rateBrokerageByRoute(const OffshoreAccumulationInput& in) const;
    double rateBrokerageForTerm(const OffshoreAccumulationInput& in) const;
    std::vector<std::string> validate(const OffshoreAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
