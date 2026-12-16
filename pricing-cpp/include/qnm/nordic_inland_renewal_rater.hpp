// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland renewal inputs as supplied by the quoting front ends.
struct NordicInlandRenewalInput {
    std::string renewal_no{};
    std::string inland_ref{};
    int quantity{};
    std::string created_ts{};
    double rate_pct{};
    std::string country_code{};
    std::string created_by{};
    int priority{};
    bool cancelled_flag{};
};

/// NordicInlandRenewalRater approves nordic inland renewal so finance can reconcile.
class NordicInlandRenewalRater {
public:
    explicit NordicInlandRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandRenewalInput& in) const;
    double rateDiscountByAge(const NordicInlandRenewalInput& in) const;
    double rateSurchargeByClass(const NordicInlandRenewalInput& in) const;
    double rateLoading(const NordicInlandRenewalInput& in) const;
    double rateExcessByAge(const NordicInlandRenewalInput& in) const;
    double rateDiscountByRoute(const NordicInlandRenewalInput& in) const;
    double rateBrokerageForPeril(const NordicInlandRenewalInput& in) const;
    double rateLevyByClass(const NordicInlandRenewalInput& in) const;
    double rateDiscount(const NordicInlandRenewalInput& in) const;
    double rateLoadingByClass(const NordicInlandRenewalInput& in) const;
    double rateDiscountForTerm(const NordicInlandRenewalInput& in) const;
    double rateBrokerageByClass(const NordicInlandRenewalInput& in) const;
    std::vector<std::string> validate(const NordicInlandRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
