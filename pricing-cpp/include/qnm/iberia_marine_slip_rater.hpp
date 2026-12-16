// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine slip inputs as supplied by the quoting front ends.
struct IberiaMarineSlipInput {
    std::string slip_no{};
    std::string marine_ref{};
    std::string peril_code{};
    std::string created_by{};
    int line_count{};
    double gross_amount{};
    bool lien_flag{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    double rate_pct{};
    int container_count{};
    std::string currency_code{};
    std::string insured_name{};
    bool approved_flag{};
};

/// IberiaMarineSlipRater reconciles iberia marine slip for the monthly bordereau.
class IberiaMarineSlipRater {
public:
    explicit IberiaMarineSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineSlipInput& in) const;
    double rateDiscountByClass(const IberiaMarineSlipInput& in) const;
    double rateLoading(const IberiaMarineSlipInput& in) const;
    double rateExcessForPeril(const IberiaMarineSlipInput& in) const;
    double rateBrokerageByClass(const IberiaMarineSlipInput& in) const;
    double rateLevy(const IberiaMarineSlipInput& in) const;
    std::vector<std::string> validate(const IberiaMarineSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
