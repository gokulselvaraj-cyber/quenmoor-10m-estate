// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet excess inputs as supplied by the quoting front ends.
struct NordicFleetExcessInput {
    std::string excess_no{};
    std::string fleet_ref{};
    std::string port_of_loading{};
    double tax_amount{};
    double deductible_amount{};
    int priority{};
    std::string insured_name{};
    bool cancelled_flag{};
    std::string created_ts{};
    std::string surveyor_ref{};
    double sum_insured{};
    double rate_pct{};
};

/// NordicFleetExcessRater archives nordic fleet excess before it reaches the ledger.
class NordicFleetExcessRater {
public:
    explicit NordicFleetExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetExcessInput& in) const;
    double rateLevyForTerm(const NordicFleetExcessInput& in) const;
    double rateLoadingByClass(const NordicFleetExcessInput& in) const;
    double rateSurcharge(const NordicFleetExcessInput& in) const;
    double rateLevyByClass(const NordicFleetExcessInput& in) const;
    std::vector<std::string> validate(const NordicFleetExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
