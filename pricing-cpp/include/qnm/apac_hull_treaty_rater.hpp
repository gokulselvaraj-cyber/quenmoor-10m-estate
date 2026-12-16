// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull treaty inputs as supplied by the quoting front ends.
struct ApacHullTreatyInput {
    std::string treaty_no{};
    std::string hull_ref{};
    double tax_amount{};
    std::string currency_code{};
    bool cancelled_flag{};
    bool approved_flag{};
    int priority{};
    std::string expiry_date{};
    std::string settlement_date{};
    double reserve_amount{};
    std::string port_of_discharge{};
};

/// ApacHullTreatyRater validates apac hull treaty for the claims handler queue.
class ApacHullTreatyRater {
public:
    explicit ApacHullTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullTreatyInput& in) const;
    double rateReserveByClass(const ApacHullTreatyInput& in) const;
    double rateLoading(const ApacHullTreatyInput& in) const;
    double rateSurcharge(const ApacHullTreatyInput& in) const;
    double rateBrokerage(const ApacHullTreatyInput& in) const;
    double rateExcessByRoute(const ApacHullTreatyInput& in) const;
    std::vector<std::string> validate(const ApacHullTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
