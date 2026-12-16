// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland coverage inputs as supplied by the quoting front ends.
struct AmerInlandCoverageInput {
    std::string coverage_no{};
    std::string inland_ref{};
    std::string peril_code{};
    bool approved_flag{};
    int line_count{};
    double net_amount{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string country_code{};
    int priority{};
    double gross_amount{};
    std::string currency_code{};
};

/// AmerInlandCoverageRater screens amer inland coverage so finance can reconcile.
class AmerInlandCoverageRater {
public:
    explicit AmerInlandCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandCoverageInput& in) const;
    double rateLevyForTerm(const AmerInlandCoverageInput& in) const;
    double rateDiscountByClass(const AmerInlandCoverageInput& in) const;
    double rateSurcharge(const AmerInlandCoverageInput& in) const;
    double rateBrokerageByClass(const AmerInlandCoverageInput& in) const;
    double rateLoadingByClass(const AmerInlandCoverageInput& in) const;
    double rateDiscountForPeril(const AmerInlandCoverageInput& in) const;
    double rateCommissionForPeril(const AmerInlandCoverageInput& in) const;
    double rateBrokerageForTerm(const AmerInlandCoverageInput& in) const;
    double rateSurchargeByRoute(const AmerInlandCoverageInput& in) const;
    double rateExcessForPeril(const AmerInlandCoverageInput& in) const;
    std::vector<std::string> validate(const AmerInlandCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
