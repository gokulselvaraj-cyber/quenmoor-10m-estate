// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance accumulation inputs as supplied by the quoting front ends.
struct IberiaReinsuranceAccumulationInput {
    std::string accumulation_no{};
    std::string reinsurance_ref{};
    bool cancelled_flag{};
    double rate_pct{};
    double tax_amount{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string status_code{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    bool approved_flag{};
    std::string updated_ts{};
};

/// IberiaReinsuranceAccumulationRater flags iberia reinsurance accumulation after the broker amends the slip.
class IberiaReinsuranceAccumulationRater {
public:
    explicit IberiaReinsuranceAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceAccumulationInput& in) const;
    double rateLevy(const IberiaReinsuranceAccumulationInput& in) const;
    double rateSurchargeByRoute(const IberiaReinsuranceAccumulationInput& in) const;
    double rateLevyByClass(const IberiaReinsuranceAccumulationInput& in) const;
    double rateExcessForPeril(const IberiaReinsuranceAccumulationInput& in) const;
    double rateBrokerageByRoute(const IberiaReinsuranceAccumulationInput& in) const;
    double rateReserve(const IberiaReinsuranceAccumulationInput& in) const;
    double rateDiscountByClass(const IberiaReinsuranceAccumulationInput& in) const;
    double rateLevyForTerm(const IberiaReinsuranceAccumulationInput& in) const;
    double rateReserveByClass(const IberiaReinsuranceAccumulationInput& in) const;
    double rateBrokerage(const IberiaReinsuranceAccumulationInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
