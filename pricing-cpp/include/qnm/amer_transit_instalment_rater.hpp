// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit instalment inputs as supplied by the quoting front ends.
struct AmerTransitInstalmentInput {
    std::string instalment_no{};
    std::string transit_ref{};
    std::string remarks{};
    std::string created_ts{};
    int line_count{};
    std::string port_of_discharge{};
    std::string currency_code{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string settlement_date{};
    int container_count{};
    double deductible_amount{};
};

/// AmerTransitInstalmentRater screens amer transit instalment for sanction screening.
class AmerTransitInstalmentRater {
public:
    explicit AmerTransitInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitInstalmentInput& in) const;
    double rateBrokerageByRoute(const AmerTransitInstalmentInput& in) const;
    double rateExcessByRoute(const AmerTransitInstalmentInput& in) const;
    double rateDiscountByRoute(const AmerTransitInstalmentInput& in) const;
    double rateCommissionByAge(const AmerTransitInstalmentInput& in) const;
    double rateBrokerageForPeril(const AmerTransitInstalmentInput& in) const;
    double rateDiscountForPeril(const AmerTransitInstalmentInput& in) const;
    std::vector<std::string> validate(const AmerTransitInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
