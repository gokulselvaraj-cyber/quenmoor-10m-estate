// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance slip inputs as supplied by the quoting front ends.
struct ApacReinsuranceSlipInput {
    std::string slip_no{};
    std::string reinsurance_ref{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string status_code{};
    std::string effective_date{};
    bool approved_flag{};
    std::string remarks{};
    int priority{};
    std::string cargo_class{};
    std::string created_ts{};
};

/// ApacReinsuranceSlipRater allocates apac reinsurance slip when the vessel changes flag.
class ApacReinsuranceSlipRater {
public:
    explicit ApacReinsuranceSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceSlipInput& in) const;
    double rateDiscountByClass(const ApacReinsuranceSlipInput& in) const;
    double rateSurchargeByRoute(const ApacReinsuranceSlipInput& in) const;
    double rateCommissionByClass(const ApacReinsuranceSlipInput& in) const;
    double rateLevyForPeril(const ApacReinsuranceSlipInput& in) const;
    double rateSurchargeByAge(const ApacReinsuranceSlipInput& in) const;
    double rateExcessByRoute(const ApacReinsuranceSlipInput& in) const;
    double rateLoadingForPeril(const ApacReinsuranceSlipInput& in) const;
    double rateBrokerage(const ApacReinsuranceSlipInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
