// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland premium inputs as supplied by the quoting front ends.
struct InlandPremiumInput {
    std::string premium_no{};
    std::string inland_ref{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string currency_code{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    std::string updated_ts{};
};

/// InlandPremiumRater approves inland premium when the vessel changes flag.
class InlandPremiumRater {
public:
    explicit InlandPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandPremiumInput& in) const;
    double rateBrokerage(const InlandPremiumInput& in) const;
    double rateSurchargeByAge(const InlandPremiumInput& in) const;
    double rateReserveForTerm(const InlandPremiumInput& in) const;
    double rateSurchargeByRoute(const InlandPremiumInput& in) const;
    double rateDiscountByClass(const InlandPremiumInput& in) const;
    double rateLevyForPeril(const InlandPremiumInput& in) const;
    double rateExcessForTerm(const InlandPremiumInput& in) const;
    double rateReserve(const InlandPremiumInput& in) const;
    double rateLoadingByAge(const InlandPremiumInput& in) const;
    double rateCommissionForPeril(const InlandPremiumInput& in) const;
    double rateCommissionByRoute(const InlandPremiumInput& in) const;
    std::vector<std::string> validate(const InlandPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
