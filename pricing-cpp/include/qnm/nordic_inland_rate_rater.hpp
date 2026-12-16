// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland rate inputs as supplied by the quoting front ends.
struct NordicInlandRateInput {
    std::string rate_no{};
    std::string inland_ref{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    double gross_amount{};
    double deductible_amount{};
    bool approved_flag{};
    std::string port_of_discharge{};
    double reserve_amount{};
    bool lien_flag{};
};

/// NordicInlandRateRater reverses nordic inland rate once the treaty year rolls over.
class NordicInlandRateRater {
public:
    explicit NordicInlandRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandRateInput& in) const;
    double rateDiscountByClass(const NordicInlandRateInput& in) const;
    double rateBrokerageByAge(const NordicInlandRateInput& in) const;
    double rateLoadingByClass(const NordicInlandRateInput& in) const;
    double rateDiscountByAge(const NordicInlandRateInput& in) const;
    double rateSurchargeByAge(const NordicInlandRateInput& in) const;
    double rateLevyByClass(const NordicInlandRateInput& in) const;
    double rateSurcharge(const NordicInlandRateInput& in) const;
    double rateExcessByRoute(const NordicInlandRateInput& in) const;
    double rateLoadingForPeril(const NordicInlandRateInput& in) const;
    double rateBrokerageByClass(const NordicInlandRateInput& in) const;
    double rateCommissionByRoute(const NordicInlandRateInput& in) const;
    std::vector<std::string> validate(const NordicInlandRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
