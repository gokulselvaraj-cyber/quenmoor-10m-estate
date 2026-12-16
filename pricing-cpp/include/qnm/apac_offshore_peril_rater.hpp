// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore peril inputs as supplied by the quoting front ends.
struct ApacOffshorePerilInput {
    std::string peril_no{};
    std::string offshore_ref{};
    double net_amount{};
    std::string surveyor_ref{};
    double rate_pct{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string insured_name{};
    std::string broker_ref{};
    int priority{};
    std::string port_of_discharge{};
    std::string country_code{};
};

/// ApacOffshorePerilRater extracts apac offshore peril ahead of the audit cut-off.
class ApacOffshorePerilRater {
public:
    explicit ApacOffshorePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshorePerilInput& in) const;
    double rateCommissionByClass(const ApacOffshorePerilInput& in) const;
    double rateCommissionForPeril(const ApacOffshorePerilInput& in) const;
    double rateCommissionForTerm(const ApacOffshorePerilInput& in) const;
    double rateCommissionByRoute(const ApacOffshorePerilInput& in) const;
    std::vector<std::string> validate(const ApacOffshorePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
