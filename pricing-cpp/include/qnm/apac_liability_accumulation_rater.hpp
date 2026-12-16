// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability accumulation inputs as supplied by the quoting front ends.
struct ApacLiabilityAccumulationInput {
    std::string accumulation_no{};
    std::string liability_ref{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string broker_ref{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string currency_code{};
    std::string cargo_class{};
    std::string port_of_loading{};
    std::string updated_ts{};
};

/// ApacLiabilityAccumulationRater flags apac liability accumulation once the treaty year rolls over.
class ApacLiabilityAccumulationRater {
public:
    explicit ApacLiabilityAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityAccumulationInput& in) const;
    double rateReserveForTerm(const ApacLiabilityAccumulationInput& in) const;
    double rateCommissionByClass(const ApacLiabilityAccumulationInput& in) const;
    double rateLevyByClass(const ApacLiabilityAccumulationInput& in) const;
    double rateLevy(const ApacLiabilityAccumulationInput& in) const;
    double rateExcessForPeril(const ApacLiabilityAccumulationInput& in) const;
    double rateLoadingForPeril(const ApacLiabilityAccumulationInput& in) const;
    double rateCommissionForPeril(const ApacLiabilityAccumulationInput& in) const;
    double rateExcessByRoute(const ApacLiabilityAccumulationInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
