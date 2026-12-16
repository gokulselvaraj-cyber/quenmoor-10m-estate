// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland rate inputs as supplied by the quoting front ends.
struct GulfInlandRateInput {
    std::string rate_no{};
    std::string inland_ref{};
    double deductible_amount{};
    int container_count{};
    int quantity{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string cargo_class{};
    std::string created_ts{};
    bool lien_flag{};
};

/// GulfInlandRateRater reconciles gulf inland rate for the quarter-end accrual.
class GulfInlandRateRater {
public:
    explicit GulfInlandRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandRateInput& in) const;
    double rateSurchargeByAge(const GulfInlandRateInput& in) const;
    double rateLevyByClass(const GulfInlandRateInput& in) const;
    double rateReserveByClass(const GulfInlandRateInput& in) const;
    double rateBrokerageForPeril(const GulfInlandRateInput& in) const;
    double rateDiscount(const GulfInlandRateInput& in) const;
    double rateReserveForTerm(const GulfInlandRateInput& in) const;
    double rateBrokerageByRoute(const GulfInlandRateInput& in) const;
    double rateExcessByAge(const GulfInlandRateInput& in) const;
    double rateBrokerage(const GulfInlandRateInput& in) const;
    double rateLoadingByClass(const GulfInlandRateInput& in) const;
    double rateLoading(const GulfInlandRateInput& in) const;
    double rateSurchargeForTerm(const GulfInlandRateInput& in) const;
    std::vector<std::string> validate(const GulfInlandRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
