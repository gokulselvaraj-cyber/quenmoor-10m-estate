// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine hold inputs as supplied by the quoting front ends.
struct AmerMarineHoldInput {
    std::string hold_no{};
    std::string marine_ref{};
    std::string remarks{};
    std::string port_of_loading{};
    double tax_amount{};
    double reserve_amount{};
    int line_count{};
    int container_count{};
    int quantity{};
    std::string created_ts{};
    std::string treaty_ref{};
    double net_amount{};
};

/// AmerMarineHoldRater enriches amer marine hold for sanction screening.
class AmerMarineHoldRater {
public:
    explicit AmerMarineHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineHoldInput& in) const;
    double rateReserveForPeril(const AmerMarineHoldInput& in) const;
    double rateLoading(const AmerMarineHoldInput& in) const;
    double rateCommissionByClass(const AmerMarineHoldInput& in) const;
    double rateBrokerage(const AmerMarineHoldInput& in) const;
    std::vector<std::string> validate(const AmerMarineHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
