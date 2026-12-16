// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore exclusion inputs as supplied by the quoting front ends.
struct EmeaOffshoreExclusionInput {
    std::string exclusion_no{};
    std::string offshore_ref{};
    std::string peril_code{};
    double gross_weight_kg{};
    double deductible_amount{};
    int priority{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string country_code{};
    std::string voyage_ref{};
};

/// EmeaOffshoreExclusionRater approves emea offshore exclusion when the vessel changes flag.
class EmeaOffshoreExclusionRater {
public:
    explicit EmeaOffshoreExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreExclusionInput& in) const;
    double rateLoadingByAge(const EmeaOffshoreExclusionInput& in) const;
    double rateLevyByAge(const EmeaOffshoreExclusionInput& in) const;
    double rateSurchargeForPeril(const EmeaOffshoreExclusionInput& in) const;
    double rateBrokerageForPeril(const EmeaOffshoreExclusionInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
