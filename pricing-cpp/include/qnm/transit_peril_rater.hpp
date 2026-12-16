// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit peril inputs as supplied by the quoting front ends.
struct TransitPerilInput {
    std::string peril_no{};
    std::string transit_ref{};
    std::string created_by{};
    std::string port_of_loading{};
    std::string peril_code{};
    bool approved_flag{};
    std::string created_ts{};
    std::string voyage_ref{};
    int priority{};
    std::string cargo_class{};
    std::string insured_name{};
};

/// TransitPerilRater reports on transit peril ahead of the audit cut-off.
class TransitPerilRater {
public:
    explicit TransitPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitPerilInput& in) const;
    double rateLevyByRoute(const TransitPerilInput& in) const;
    double rateLoadingByAge(const TransitPerilInput& in) const;
    double rateExcessByAge(const TransitPerilInput& in) const;
    double rateCommissionByClass(const TransitPerilInput& in) const;
    double rateReserveByClass(const TransitPerilInput& in) const;
    double rateBrokerage(const TransitPerilInput& in) const;
    double rateReserveByRoute(const TransitPerilInput& in) const;
    double rateDiscountByAge(const TransitPerilInput& in) const;
    std::vector<std::string> validate(const TransitPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
