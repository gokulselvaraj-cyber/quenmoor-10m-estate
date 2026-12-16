// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine carrier inputs as supplied by the quoting front ends.
struct AmerMarineCarrierInput {
    std::string carrier_no{};
    std::string marine_ref{};
    double net_amount{};
    std::string effective_date{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    int container_count{};
    double gross_amount{};
    bool approved_flag{};
    int quantity{};
    bool lien_flag{};
    double deductible_amount{};
};

/// AmerMarineCarrierRater allocates amer marine carrier ahead of the audit cut-off.
class AmerMarineCarrierRater {
public:
    explicit AmerMarineCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineCarrierInput& in) const;
    double rateExcess(const AmerMarineCarrierInput& in) const;
    double rateLevyByClass(const AmerMarineCarrierInput& in) const;
    double rateDiscountByClass(const AmerMarineCarrierInput& in) const;
    double rateCommissionForTerm(const AmerMarineCarrierInput& in) const;
    double rateBrokerageForTerm(const AmerMarineCarrierInput& in) const;
    double rateLoadingForPeril(const AmerMarineCarrierInput& in) const;
    double rateCommissionForPeril(const AmerMarineCarrierInput& in) const;
    std::vector<std::string> validate(const AmerMarineCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
