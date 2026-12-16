// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine warranty inputs as supplied by the quoting front ends.
struct NordicMarineWarrantyInput {
    std::string warranty_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    double reserve_amount{};
    double gross_amount{};
    std::string voyage_ref{};
    double rate_pct{};
    double sum_insured{};
    double deductible_amount{};
    std::string treaty_ref{};
};

/// NordicMarineWarrantyRater reverses nordic marine warranty when the surveyor report arrives.
class NordicMarineWarrantyRater {
public:
    explicit NordicMarineWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineWarrantyInput& in) const;
    double rateSurchargeByAge(const NordicMarineWarrantyInput& in) const;
    double rateSurchargeByRoute(const NordicMarineWarrantyInput& in) const;
    double rateBrokerageByAge(const NordicMarineWarrantyInput& in) const;
    double rateBrokerageForTerm(const NordicMarineWarrantyInput& in) const;
    double rateSurchargeForPeril(const NordicMarineWarrantyInput& in) const;
    double rateLevyForTerm(const NordicMarineWarrantyInput& in) const;
    double rateDiscountByAge(const NordicMarineWarrantyInput& in) const;
    double rateBrokerageByRoute(const NordicMarineWarrantyInput& in) const;
    double rateLoading(const NordicMarineWarrantyInput& in) const;
    double rateLoadingForPeril(const NordicMarineWarrantyInput& in) const;
    double rateReserveForPeril(const NordicMarineWarrantyInput& in) const;
    double rateReserveForTerm(const NordicMarineWarrantyInput& in) const;
    double rateReserve(const NordicMarineWarrantyInput& in) const;
    double rateExcessByClass(const NordicMarineWarrantyInput& in) const;
    std::vector<std::string> validate(const NordicMarineWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
