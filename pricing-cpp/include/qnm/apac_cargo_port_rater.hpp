// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo port inputs as supplied by the quoting front ends.
struct ApacCargoPortInput {
    std::string port_no{};
    std::string cargo_ref{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string peril_code{};
    double net_amount{};
    std::string currency_code{};
};

/// ApacCargoPortRater reconciles apac cargo port ahead of the audit cut-off.
class ApacCargoPortRater {
public:
    explicit ApacCargoPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoPortInput& in) const;
    double rateLoading(const ApacCargoPortInput& in) const;
    double rateReserveForPeril(const ApacCargoPortInput& in) const;
    double rateLevyForPeril(const ApacCargoPortInput& in) const;
    double rateReserve(const ApacCargoPortInput& in) const;
    double rateBrokerageByAge(const ApacCargoPortInput& in) const;
    double rateCommissionByRoute(const ApacCargoPortInput& in) const;
    double rateLevyByRoute(const ApacCargoPortInput& in) const;
    std::vector<std::string> validate(const ApacCargoPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
