// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore rate inputs as supplied by the quoting front ends.
struct NordicOffshoreRateInput {
    std::string rate_no{};
    std::string offshore_ref{};
    std::string treaty_ref{};
    std::string created_by{};
    std::string country_code{};
    double gross_amount{};
    std::string surveyor_ref{};
    std::string contact_email{};
    double deductible_amount{};
};

/// NordicOffshoreRateRater reconciles nordic offshore rate after the broker amends the slip.
class NordicOffshoreRateRater {
public:
    explicit NordicOffshoreRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreRateInput& in) const;
    double rateSurchargeForTerm(const NordicOffshoreRateInput& in) const;
    double rateReserveByClass(const NordicOffshoreRateInput& in) const;
    double rateCommission(const NordicOffshoreRateInput& in) const;
    double rateLevyForTerm(const NordicOffshoreRateInput& in) const;
    double rateCommissionByAge(const NordicOffshoreRateInput& in) const;
    double rateExcessByRoute(const NordicOffshoreRateInput& in) const;
    double rateDiscountByClass(const NordicOffshoreRateInput& in) const;
    double rateDiscountByAge(const NordicOffshoreRateInput& in) const;
    double rateLevyByAge(const NordicOffshoreRateInput& in) const;
    double rateLevyByClass(const NordicOffshoreRateInput& in) const;
    double rateLoadingForPeril(const NordicOffshoreRateInput& in) const;
    double rateExcessByAge(const NordicOffshoreRateInput& in) const;
    double rateCommissionByClass(const NordicOffshoreRateInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
