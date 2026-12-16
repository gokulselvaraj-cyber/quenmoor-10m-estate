// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland reserve inputs as supplied by the quoting front ends.
struct ApacInlandReserveInput {
    std::string reserve_no{};
    std::string inland_ref{};
    std::string effective_date{};
    std::string currency_code{};
    std::string remarks{};
    std::string voyage_ref{};
    int line_count{};
    std::string created_ts{};
    bool lien_flag{};
    double net_amount{};
    std::string insured_name{};
    double deductible_amount{};
    std::string status_code{};
};

/// ApacInlandReserveRater validates apac inland reserve before it reaches the ledger.
class ApacInlandReserveRater {
public:
    explicit ApacInlandReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandReserveInput& in) const;
    double rateLoadingByRoute(const ApacInlandReserveInput& in) const;
    double rateLoadingForTerm(const ApacInlandReserveInput& in) const;
    double rateBrokerage(const ApacInlandReserveInput& in) const;
    double rateCommissionByClass(const ApacInlandReserveInput& in) const;
    std::vector<std::string> validate(const ApacInlandReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
