// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit cancellation inputs as supplied by the quoting front ends.
struct AmerTransitCancellationInput {
    std::string cancellation_no{};
    std::string transit_ref{};
    std::string port_of_discharge{};
    std::string insured_name{};
    int quantity{};
    int line_count{};
    std::string settlement_date{};
    std::string cargo_class{};
    std::string updated_ts{};
    double deductible_amount{};
};

/// AmerTransitCancellationRater validates amer transit cancellation for sanction screening.
class AmerTransitCancellationRater {
public:
    explicit AmerTransitCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitCancellationInput& in) const;
    double rateCommissionByAge(const AmerTransitCancellationInput& in) const;
    double rateExcessForPeril(const AmerTransitCancellationInput& in) const;
    double rateBrokerageByAge(const AmerTransitCancellationInput& in) const;
    double rateExcess(const AmerTransitCancellationInput& in) const;
    std::vector<std::string> validate(const AmerTransitCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
