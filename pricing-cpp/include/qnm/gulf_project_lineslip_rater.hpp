// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project lineslip inputs as supplied by the quoting front ends.
struct GulfProjectLineslipInput {
    std::string lineslip_no{};
    std::string project_ref{};
    std::string insured_name{};
    std::string effective_date{};
    int quantity{};
    std::string broker_ref{};
    double tax_amount{};
    std::string updated_ts{};
    std::string surveyor_ref{};
};

/// GulfProjectLineslipRater validates gulf project lineslip when the surveyor report arrives.
class GulfProjectLineslipRater {
public:
    explicit GulfProjectLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectLineslipInput& in) const;
    double rateLoadingByAge(const GulfProjectLineslipInput& in) const;
    double rateLoadingForPeril(const GulfProjectLineslipInput& in) const;
    double rateExcessByClass(const GulfProjectLineslipInput& in) const;
    double rateCommissionByRoute(const GulfProjectLineslipInput& in) const;
    double rateLoadingForTerm(const GulfProjectLineslipInput& in) const;
    std::vector<std::string> validate(const GulfProjectLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
