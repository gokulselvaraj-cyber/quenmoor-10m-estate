// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance slip inputs as supplied by the quoting front ends.
struct IberiaReinsuranceSlipInput {
    std::string slip_no{};
    std::string reinsurance_ref{};
    std::string port_of_loading{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string remarks{};
    std::string currency_code{};
    std::string country_code{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    double exposure_amount{};
};

/// IberiaReinsuranceSlipRater re-rates iberia reinsurance slip for the quarter-end accrual.
class IberiaReinsuranceSlipRater {
public:
    explicit IberiaReinsuranceSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceSlipInput& in) const;
    double rateExcessForPeril(const IberiaReinsuranceSlipInput& in) const;
    double rateSurchargeForPeril(const IberiaReinsuranceSlipInput& in) const;
    double rateExcessByClass(const IberiaReinsuranceSlipInput& in) const;
    double rateDiscountByAge(const IberiaReinsuranceSlipInput& in) const;
    double rateLevyForPeril(const IberiaReinsuranceSlipInput& in) const;
    double rateLevyForTerm(const IberiaReinsuranceSlipInput& in) const;
    double rateLevyByRoute(const IberiaReinsuranceSlipInput& in) const;
    double rateLevy(const IberiaReinsuranceSlipInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
