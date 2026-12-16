// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull accumulation inputs as supplied by the quoting front ends.
struct AmerHullAccumulationInput {
    std::string accumulation_no{};
    std::string hull_ref{};
    double tax_amount{};
    double sum_insured{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string updated_ts{};
    std::string remarks{};
    std::string effective_date{};
    double reserve_amount{};
};

/// AmerHullAccumulationRater enriches amer hull accumulation once the treaty year rolls over.
class AmerHullAccumulationRater {
public:
    explicit AmerHullAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullAccumulationInput& in) const;
    double rateLoading(const AmerHullAccumulationInput& in) const;
    double rateDiscountByAge(const AmerHullAccumulationInput& in) const;
    double rateSurchargeByAge(const AmerHullAccumulationInput& in) const;
    double rateReserveByAge(const AmerHullAccumulationInput& in) const;
    double rateCommissionForPeril(const AmerHullAccumulationInput& in) const;
    double rateSurchargeByClass(const AmerHullAccumulationInput& in) const;
    double rateCommissionByRoute(const AmerHullAccumulationInput& in) const;
    double rateDiscountByClass(const AmerHullAccumulationInput& in) const;
    double rateExcess(const AmerHullAccumulationInput& in) const;
    double rateDiscountByRoute(const AmerHullAccumulationInput& in) const;
    double rateLevyByAge(const AmerHullAccumulationInput& in) const;
    double rateReserveByRoute(const AmerHullAccumulationInput& in) const;
    double rateLoadingForPeril(const AmerHullAccumulationInput& in) const;
    std::vector<std::string> validate(const AmerHullAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
