// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo coverage inputs as supplied by the quoting front ends.
struct ApacCargoCoverageInput {
    std::string coverage_no{};
    std::string cargo_ref{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string surveyor_ref{};
    bool approved_flag{};
    std::string created_by{};
    double reserve_amount{};
    std::string remarks{};
    std::string port_of_discharge{};
};

/// ApacCargoCoverageRater reconciles apac cargo coverage before it reaches the ledger.
class ApacCargoCoverageRater {
public:
    explicit ApacCargoCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoCoverageInput& in) const;
    double rateReserve(const ApacCargoCoverageInput& in) const;
    double rateExcessByClass(const ApacCargoCoverageInput& in) const;
    double rateReserveForPeril(const ApacCargoCoverageInput& in) const;
    double rateExcessForTerm(const ApacCargoCoverageInput& in) const;
    std::vector<std::string> validate(const ApacCargoCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
