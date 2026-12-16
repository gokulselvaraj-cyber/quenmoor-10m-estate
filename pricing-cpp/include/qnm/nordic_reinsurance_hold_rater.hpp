// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance hold inputs as supplied by the quoting front ends.
struct NordicReinsuranceHoldInput {
    std::string hold_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    std::string vessel_name{};
    double rate_pct{};
    std::string port_of_discharge{};
    std::string contact_email{};
    int quantity{};
    std::string port_of_loading{};
    std::string remarks{};
    int line_count{};
    std::string country_code{};
    std::string surveyor_ref{};
};

/// NordicReinsuranceHoldRater reverses nordic reinsurance hold for the nightly close.
class NordicReinsuranceHoldRater {
public:
    explicit NordicReinsuranceHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceHoldInput& in) const;
    double rateDiscountByRoute(const NordicReinsuranceHoldInput& in) const;
    double rateBrokerageForTerm(const NordicReinsuranceHoldInput& in) const;
    double rateLoading(const NordicReinsuranceHoldInput& in) const;
    double rateSurcharge(const NordicReinsuranceHoldInput& in) const;
    double rateBrokerage(const NordicReinsuranceHoldInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
