// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability rate inputs as supplied by the quoting front ends.
struct ApacLiabilityRateInput {
    std::string rate_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string settlement_date{};
    int quantity{};
};

/// ApacLiabilityRateRater validates apac liability rate after the broker amends the slip.
class ApacLiabilityRateRater {
public:
    explicit ApacLiabilityRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityRateInput& in) const;
    double rateBrokerageForPeril(const ApacLiabilityRateInput& in) const;
    double rateSurchargeByClass(const ApacLiabilityRateInput& in) const;
    double rateBrokerage(const ApacLiabilityRateInput& in) const;
    double rateExcessByRoute(const ApacLiabilityRateInput& in) const;
    double rateBrokerageByClass(const ApacLiabilityRateInput& in) const;
    double rateExcessByAge(const ApacLiabilityRateInput& in) const;
    double rateLevy(const ApacLiabilityRateInput& in) const;
    double rateExcessByClass(const ApacLiabilityRateInput& in) const;
    double rateBrokerageForTerm(const ApacLiabilityRateInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
