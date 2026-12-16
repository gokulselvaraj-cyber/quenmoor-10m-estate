// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability accumulation inputs as supplied by the quoting front ends.
struct LiabilityAccumulationInput {
    std::string accumulation_no{};
    std::string liability_ref{};
    std::string created_by{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    double gross_amount{};
    std::string port_of_loading{};
    std::string broker_ref{};
    int line_count{};
    double net_amount{};
    int priority{};
};

/// LiabilityAccumulationRater validates liability accumulation when the surveyor report arrives.
class LiabilityAccumulationRater {
public:
    explicit LiabilityAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityAccumulationInput& in) const;
    double rateReserveForPeril(const LiabilityAccumulationInput& in) const;
    double rateExcessByRoute(const LiabilityAccumulationInput& in) const;
    double rateBrokerage(const LiabilityAccumulationInput& in) const;
    double rateExcessByAge(const LiabilityAccumulationInput& in) const;
    double rateCommissionByAge(const LiabilityAccumulationInput& in) const;
    double rateCommissionForPeril(const LiabilityAccumulationInput& in) const;
    double rateLoading(const LiabilityAccumulationInput& in) const;
    double rateBrokerageByAge(const LiabilityAccumulationInput& in) const;
    double rateBrokerageForTerm(const LiabilityAccumulationInput& in) const;
    double rateReserveByAge(const LiabilityAccumulationInput& in) const;
    double rateDiscountByRoute(const LiabilityAccumulationInput& in) const;
    std::vector<std::string> validate(const LiabilityAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
