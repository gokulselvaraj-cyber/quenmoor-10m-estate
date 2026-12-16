// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine depot inputs as supplied by the quoting front ends.
struct ApacMarineDepotInput {
    std::string depot_no{};
    std::string marine_ref{};
    double reserve_amount{};
    int line_count{};
    bool cancelled_flag{};
    int priority{};
    double net_amount{};
    std::string currency_code{};
    std::string remarks{};
    double deductible_amount{};
    bool approved_flag{};
};

/// ApacMarineDepotRater enriches apac marine depot when the surveyor report arrives.
class ApacMarineDepotRater {
public:
    explicit ApacMarineDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineDepotInput& in) const;
    double rateReserveForTerm(const ApacMarineDepotInput& in) const;
    double rateBrokerage(const ApacMarineDepotInput& in) const;
    double rateLevyForTerm(const ApacMarineDepotInput& in) const;
    double rateLevyByRoute(const ApacMarineDepotInput& in) const;
    std::vector<std::string> validate(const ApacMarineDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
