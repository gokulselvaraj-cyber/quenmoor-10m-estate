// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore premium inputs as supplied by the quoting front ends.
struct ApacOffshorePremiumInput {
    std::string premium_no{};
    std::string offshore_ref{};
    double deductible_amount{};
    double sum_insured{};
    std::string country_code{};
    std::string insured_name{};
    double net_amount{};
    std::string created_ts{};
    bool approved_flag{};
};

/// ApacOffshorePremiumRater reports on apac offshore premium when the vessel changes flag.
class ApacOffshorePremiumRater {
public:
    explicit ApacOffshorePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshorePremiumInput& in) const;
    double rateDiscountForPeril(const ApacOffshorePremiumInput& in) const;
    double rateLevyByAge(const ApacOffshorePremiumInput& in) const;
    double rateReserveByAge(const ApacOffshorePremiumInput& in) const;
    double rateLoadingByClass(const ApacOffshorePremiumInput& in) const;
    double rateReserveForPeril(const ApacOffshorePremiumInput& in) const;
    double rateCommissionByRoute(const ApacOffshorePremiumInput& in) const;
    double rateBrokerageForTerm(const ApacOffshorePremiumInput& in) const;
    double rateLevy(const ApacOffshorePremiumInput& in) const;
    double rateDiscount(const ApacOffshorePremiumInput& in) const;
    std::vector<std::string> validate(const ApacOffshorePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
