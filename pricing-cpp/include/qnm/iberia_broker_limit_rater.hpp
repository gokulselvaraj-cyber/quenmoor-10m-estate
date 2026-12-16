// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker limit inputs as supplied by the quoting front ends.
struct IberiaBrokerLimitInput {
    std::string limit_no{};
    std::string broker_ref{};
    double reserve_amount{};
    double gross_weight_kg{};
    std::string settlement_date{};
    int quantity{};
    std::string effective_date{};
    std::string cargo_class{};
    std::string port_of_loading{};
    std::string status_code{};
    std::string port_of_discharge{};
};

/// IberiaBrokerLimitRater extracts iberia broker limit once the treaty year rolls over.
class IberiaBrokerLimitRater {
public:
    explicit IberiaBrokerLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerLimitInput& in) const;
    double rateExcessByAge(const IberiaBrokerLimitInput& in) const;
    double rateBrokerageForTerm(const IberiaBrokerLimitInput& in) const;
    double rateLoadingForTerm(const IberiaBrokerLimitInput& in) const;
    double rateReserveForPeril(const IberiaBrokerLimitInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
