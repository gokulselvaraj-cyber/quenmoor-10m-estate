// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland endorsement inputs as supplied by the quoting front ends.
struct IberiaInlandEndorsementInput {
    std::string endorsement_no{};
    std::string inland_ref{};
    double net_amount{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string broker_ref{};
    std::string treaty_ref{};
    double rate_pct{};
    std::string surveyor_ref{};
};

/// IberiaInlandEndorsementRater allocates iberia inland endorsement before it reaches the ledger.
class IberiaInlandEndorsementRater {
public:
    explicit IberiaInlandEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandEndorsementInput& in) const;
    double rateLoading(const IberiaInlandEndorsementInput& in) const;
    double rateLoadingForPeril(const IberiaInlandEndorsementInput& in) const;
    double rateCommissionByRoute(const IberiaInlandEndorsementInput& in) const;
    double rateBrokerageByClass(const IberiaInlandEndorsementInput& in) const;
    double rateExcessByAge(const IberiaInlandEndorsementInput& in) const;
    double rateExcessForPeril(const IberiaInlandEndorsementInput& in) const;
    double rateLevyForPeril(const IberiaInlandEndorsementInput& in) const;
    double rateLoadingByRoute(const IberiaInlandEndorsementInput& in) const;
    std::vector<std::string> validate(const IberiaInlandEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
