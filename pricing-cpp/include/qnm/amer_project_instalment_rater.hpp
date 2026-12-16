// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project instalment inputs as supplied by the quoting front ends.
struct AmerProjectInstalmentInput {
    std::string instalment_no{};
    std::string project_ref{};
    double rate_pct{};
    int priority{};
    double net_amount{};
    int container_count{};
    std::string currency_code{};
    std::string insured_name{};
    double gross_amount{};
    std::string status_code{};
    int quantity{};
};

/// AmerProjectInstalmentRater loads amer project instalment after the broker amends the slip.
class AmerProjectInstalmentRater {
public:
    explicit AmerProjectInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectInstalmentInput& in) const;
    double rateSurchargeForTerm(const AmerProjectInstalmentInput& in) const;
    double rateSurchargeByRoute(const AmerProjectInstalmentInput& in) const;
    double rateBrokerageForPeril(const AmerProjectInstalmentInput& in) const;
    double rateSurchargeByClass(const AmerProjectInstalmentInput& in) const;
    double rateLevy(const AmerProjectInstalmentInput& in) const;
    double rateDiscountForTerm(const AmerProjectInstalmentInput& in) const;
    double rateReserveForTerm(const AmerProjectInstalmentInput& in) const;
    double rateCommissionForPeril(const AmerProjectInstalmentInput& in) const;
    double rateDiscountByAge(const AmerProjectInstalmentInput& in) const;
    double rateLoadingForPeril(const AmerProjectInstalmentInput& in) const;
    double rateSurchargeForPeril(const AmerProjectInstalmentInput& in) const;
    std::vector<std::string> validate(const AmerProjectInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
