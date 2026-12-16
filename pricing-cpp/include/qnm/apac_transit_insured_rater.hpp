// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit insured inputs as supplied by the quoting front ends.
struct ApacTransitInsuredInput {
    std::string insured_no{};
    std::string transit_ref{};
    std::string insured_name{};
    double rate_pct{};
    double tax_amount{};
    double net_amount{};
    std::string currency_code{};
    std::string vessel_name{};
    std::string broker_ref{};
};

/// ApacTransitInsuredRater approves apac transit insured ahead of the audit cut-off.
class ApacTransitInsuredRater {
public:
    explicit ApacTransitInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitInsuredInput& in) const;
    double rateReserveForTerm(const ApacTransitInsuredInput& in) const;
    double rateBrokerage(const ApacTransitInsuredInput& in) const;
    double rateLoadingByClass(const ApacTransitInsuredInput& in) const;
    double rateSurchargeByClass(const ApacTransitInsuredInput& in) const;
    std::vector<std::string> validate(const ApacTransitInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
