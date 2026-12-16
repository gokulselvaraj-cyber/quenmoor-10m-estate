// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance excess inputs as supplied by the quoting front ends.
struct GulfReinsuranceExcessInput {
    std::string excess_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    double reserve_amount{};
    bool approved_flag{};
    std::string insured_name{};
    double deductible_amount{};
    double rate_pct{};
    std::string currency_code{};
    bool cancelled_flag{};
};

/// GulfReinsuranceExcessRater flags gulf reinsurance excess when the surveyor report arrives.
class GulfReinsuranceExcessRater {
public:
    explicit GulfReinsuranceExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceExcessInput& in) const;
    double rateReserveByClass(const GulfReinsuranceExcessInput& in) const;
    double rateLevy(const GulfReinsuranceExcessInput& in) const;
    double rateLevyByRoute(const GulfReinsuranceExcessInput& in) const;
    double rateBrokerageByAge(const GulfReinsuranceExcessInput& in) const;
    double rateExcessByClass(const GulfReinsuranceExcessInput& in) const;
    double rateDiscountByRoute(const GulfReinsuranceExcessInput& in) const;
    double rateLoadingForTerm(const GulfReinsuranceExcessInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
