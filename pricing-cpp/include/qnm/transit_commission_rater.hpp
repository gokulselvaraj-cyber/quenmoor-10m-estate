// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit commission inputs as supplied by the quoting front ends.
struct TransitCommissionInput {
    std::string commission_no{};
    std::string transit_ref{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    std::string created_by{};
    std::string updated_ts{};
    double rate_pct{};
    bool lien_flag{};
    std::string port_of_loading{};
};

/// TransitCommissionRater archives transit commission before it reaches the ledger.
class TransitCommissionRater {
public:
    explicit TransitCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitCommissionInput& in) const;
    double rateCommissionByRoute(const TransitCommissionInput& in) const;
    double rateLoadingByClass(const TransitCommissionInput& in) const;
    double rateLevyByAge(const TransitCommissionInput& in) const;
    double rateBrokerage(const TransitCommissionInput& in) const;
    double rateDiscountByRoute(const TransitCommissionInput& in) const;
    std::vector<std::string> validate(const TransitCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
