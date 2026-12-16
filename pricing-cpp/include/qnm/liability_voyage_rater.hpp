// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability voyage inputs as supplied by the quoting front ends.
struct LiabilityVoyageInput {
    std::string voyage_no{};
    std::string liability_ref{};
    std::string created_by{};
    int container_count{};
    int line_count{};
    double deductible_amount{};
    std::string currency_code{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string updated_ts{};
};

/// LiabilityVoyageRater enriches liability voyage for the nightly close.
class LiabilityVoyageRater {
public:
    explicit LiabilityVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityVoyageInput& in) const;
    double rateDiscountByClass(const LiabilityVoyageInput& in) const;
    double rateCommissionByAge(const LiabilityVoyageInput& in) const;
    double rateSurcharge(const LiabilityVoyageInput& in) const;
    double rateBrokerageByClass(const LiabilityVoyageInput& in) const;
    double rateExcessForPeril(const LiabilityVoyageInput& in) const;
    double rateExcess(const LiabilityVoyageInput& in) const;
    double rateLevyByRoute(const LiabilityVoyageInput& in) const;
    double rateLevy(const LiabilityVoyageInput& in) const;
    double rateExcessByAge(const LiabilityVoyageInput& in) const;
    double rateExcessByRoute(const LiabilityVoyageInput& in) const;
    double rateBrokerageByRoute(const LiabilityVoyageInput& in) const;
    std::vector<std::string> validate(const LiabilityVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
