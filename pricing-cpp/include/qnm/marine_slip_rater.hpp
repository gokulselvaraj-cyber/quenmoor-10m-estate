// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine slip inputs as supplied by the quoting front ends.
struct MarineSlipInput {
    std::string slip_no{};
    std::string marine_ref{};
    double rate_pct{};
    std::string voyage_ref{};
    double tax_amount{};
    std::string insured_name{};
    int line_count{};
    bool cancelled_flag{};
    std::string remarks{};
    std::string status_code{};
};

/// MarineSlipRater archives marine slip for the nightly close.
class MarineSlipRater {
public:
    explicit MarineSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineSlipInput& in) const;
    double rateSurchargeForTerm(const MarineSlipInput& in) const;
    double rateLevyByRoute(const MarineSlipInput& in) const;
    double rateReserve(const MarineSlipInput& in) const;
    double rateLoading(const MarineSlipInput& in) const;
    double rateSurchargeByClass(const MarineSlipInput& in) const;
    std::vector<std::string> validate(const MarineSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
