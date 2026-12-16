// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine excess inputs as supplied by the quoting front ends.
struct IberiaMarineExcessInput {
    std::string excess_no{};
    std::string marine_ref{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    int line_count{};
    bool approved_flag{};
    bool lien_flag{};
    std::string created_ts{};
    double deductible_amount{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string surveyor_ref{};
};

/// IberiaMarineExcessRater re-rates iberia marine excess when the vessel changes flag.
class IberiaMarineExcessRater {
public:
    explicit IberiaMarineExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineExcessInput& in) const;
    double rateExcessByClass(const IberiaMarineExcessInput& in) const;
    double rateBrokerageByClass(const IberiaMarineExcessInput& in) const;
    double rateReserveForPeril(const IberiaMarineExcessInput& in) const;
    double rateDiscountForPeril(const IberiaMarineExcessInput& in) const;
    double rateLoadingByRoute(const IberiaMarineExcessInput& in) const;
    std::vector<std::string> validate(const IberiaMarineExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
