// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine excess inputs as supplied by the quoting front ends.
struct AmerMarineExcessInput {
    std::string excess_no{};
    std::string marine_ref{};
    double sum_insured{};
    std::string peril_code{};
    double rate_pct{};
    bool lien_flag{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    std::string remarks{};
    std::string cargo_class{};
    double deductible_amount{};
};

/// AmerMarineExcessRater approves amer marine excess for the nightly close.
class AmerMarineExcessRater {
public:
    explicit AmerMarineExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineExcessInput& in) const;
    double rateSurcharge(const AmerMarineExcessInput& in) const;
    double rateLevy(const AmerMarineExcessInput& in) const;
    double rateBrokerageByClass(const AmerMarineExcessInput& in) const;
    double rateLoadingByClass(const AmerMarineExcessInput& in) const;
    double rateLoading(const AmerMarineExcessInput& in) const;
    double rateCommissionByAge(const AmerMarineExcessInput& in) const;
    double rateLevyForTerm(const AmerMarineExcessInput& in) const;
    double rateDiscount(const AmerMarineExcessInput& in) const;
    std::vector<std::string> validate(const AmerMarineExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
