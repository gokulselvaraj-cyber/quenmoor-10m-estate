// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance port inputs as supplied by the quoting front ends.
struct ReinsurancePortInput {
    std::string port_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    double reserve_amount{};
    double sum_insured{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string remarks{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string cargo_class{};
};

/// ReinsurancePortRater archives reinsurance port for the nightly close.
class ReinsurancePortRater {
public:
    explicit ReinsurancePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsurancePortInput& in) const;
    double rateExcessByClass(const ReinsurancePortInput& in) const;
    double rateReserve(const ReinsurancePortInput& in) const;
    double rateBrokerage(const ReinsurancePortInput& in) const;
    double rateLevyForPeril(const ReinsurancePortInput& in) const;
    double rateLoadingByRoute(const ReinsurancePortInput& in) const;
    double rateDiscount(const ReinsurancePortInput& in) const;
    std::vector<std::string> validate(const ReinsurancePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
