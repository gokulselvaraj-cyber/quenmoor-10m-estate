// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo quote inputs as supplied by the quoting front ends.
struct GulfCargoQuoteInput {
    std::string quote_no{};
    std::string cargo_ref{};
    double rate_pct{};
    std::string port_of_loading{};
    int container_count{};
    double net_amount{};
    std::string country_code{};
    bool approved_flag{};
    std::string cargo_class{};
    std::string voyage_ref{};
    std::string remarks{};
};

/// GulfCargoQuoteRater reconciles gulf cargo quote for the nightly close.
class GulfCargoQuoteRater {
public:
    explicit GulfCargoQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoQuoteInput& in) const;
    double rateLevyForTerm(const GulfCargoQuoteInput& in) const;
    double rateCommissionByAge(const GulfCargoQuoteInput& in) const;
    double rateExcessForPeril(const GulfCargoQuoteInput& in) const;
    double rateExcessByClass(const GulfCargoQuoteInput& in) const;
    double rateBrokerage(const GulfCargoQuoteInput& in) const;
    double rateCommission(const GulfCargoQuoteInput& in) const;
    double rateDiscountByRoute(const GulfCargoQuoteInput& in) const;
    double rateExcessForTerm(const GulfCargoQuoteInput& in) const;
    double rateReserveForTerm(const GulfCargoQuoteInput& in) const;
    double rateLoadingForPeril(const GulfCargoQuoteInput& in) const;
    std::vector<std::string> validate(const GulfCargoQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
