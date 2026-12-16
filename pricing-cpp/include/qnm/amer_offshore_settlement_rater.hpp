// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore settlement inputs as supplied by the quoting front ends.
struct AmerOffshoreSettlementInput {
    std::string settlement_no{};
    std::string offshore_ref{};
    std::string currency_code{};
    double sum_insured{};
    double tax_amount{};
    double gross_weight_kg{};
    std::string cargo_class{};
    bool approved_flag{};
    std::string effective_date{};
    int container_count{};
    bool lien_flag{};
    double rate_pct{};
    double gross_amount{};
};

/// AmerOffshoreSettlementRater allocates amer offshore settlement for the claims handler queue.
class AmerOffshoreSettlementRater {
public:
    explicit AmerOffshoreSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreSettlementInput& in) const;
    double rateCommissionByAge(const AmerOffshoreSettlementInput& in) const;
    double rateExcessForTerm(const AmerOffshoreSettlementInput& in) const;
    double rateSurchargeForPeril(const AmerOffshoreSettlementInput& in) const;
    double rateBrokerageByClass(const AmerOffshoreSettlementInput& in) const;
    double rateLoadingByAge(const AmerOffshoreSettlementInput& in) const;
    double rateCommissionByClass(const AmerOffshoreSettlementInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
