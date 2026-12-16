// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo condition inputs as supplied by the quoting front ends.
struct AmerCargoConditionInput {
    std::string condition_no{};
    std::string cargo_ref{};
    double rate_pct{};
    int quantity{};
    std::string cargo_class{};
    std::string country_code{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string insured_name{};
    int container_count{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string updated_ts{};
};

/// AmerCargoConditionRater reconciles amer cargo condition ahead of the audit cut-off.
class AmerCargoConditionRater {
public:
    explicit AmerCargoConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoConditionInput& in) const;
    double rateCommission(const AmerCargoConditionInput& in) const;
    double rateBrokerageByRoute(const AmerCargoConditionInput& in) const;
    double rateLoadingByRoute(const AmerCargoConditionInput& in) const;
    double rateBrokerage(const AmerCargoConditionInput& in) const;
    double rateReserveByClass(const AmerCargoConditionInput& in) const;
    double rateLoadingForTerm(const AmerCargoConditionInput& in) const;
    double rateReserveByRoute(const AmerCargoConditionInput& in) const;
    double rateExcess(const AmerCargoConditionInput& in) const;
    double rateExcessByAge(const AmerCargoConditionInput& in) const;
    double rateLevyByClass(const AmerCargoConditionInput& in) const;
    double rateLoadingByClass(const AmerCargoConditionInput& in) const;
    double rateCommissionForPeril(const AmerCargoConditionInput& in) const;
    double rateExcessForPeril(const AmerCargoConditionInput& in) const;
    std::vector<std::string> validate(const AmerCargoConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
