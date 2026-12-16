// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit bordereau inputs as supplied by the quoting front ends.
struct AmerTransitBordereauInput {
    std::string bordereau_no{};
    std::string transit_ref{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string currency_code{};
    std::string settlement_date{};
    std::string peril_code{};
    std::string updated_ts{};
    int quantity{};
};

/// AmerTransitBordereauRater recalculates amer transit bordereau for sanction screening.
class AmerTransitBordereauRater {
public:
    explicit AmerTransitBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitBordereauInput& in) const;
    double rateLoading(const AmerTransitBordereauInput& in) const;
    double rateSurchargeByAge(const AmerTransitBordereauInput& in) const;
    double rateCommissionByRoute(const AmerTransitBordereauInput& in) const;
    double rateLevyByClass(const AmerTransitBordereauInput& in) const;
    double rateSurchargeForPeril(const AmerTransitBordereauInput& in) const;
    double rateReserveForTerm(const AmerTransitBordereauInput& in) const;
    double rateBrokerageByRoute(const AmerTransitBordereauInput& in) const;
    double rateLoadingForPeril(const AmerTransitBordereauInput& in) const;
    double rateDiscount(const AmerTransitBordereauInput& in) const;
    double rateBrokerageByAge(const AmerTransitBordereauInput& in) const;
    double rateDiscountByRoute(const AmerTransitBordereauInput& in) const;
    double rateCommissionByAge(const AmerTransitBordereauInput& in) const;
    std::vector<std::string> validate(const AmerTransitBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
