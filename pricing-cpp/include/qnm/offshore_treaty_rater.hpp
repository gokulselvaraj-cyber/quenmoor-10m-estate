// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore treaty inputs as supplied by the quoting front ends.
struct OffshoreTreatyInput {
    std::string treaty_no{};
    std::string offshore_ref{};
    std::string created_ts{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string created_by{};
    int quantity{};
    std::string country_code{};
    std::string voyage_ref{};
};

/// OffshoreTreatyRater archives offshore treaty before it reaches the ledger.
class OffshoreTreatyRater {
public:
    explicit OffshoreTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreTreatyInput& in) const;
    double rateDiscountForTerm(const OffshoreTreatyInput& in) const;
    double rateReserve(const OffshoreTreatyInput& in) const;
    double rateSurchargeByAge(const OffshoreTreatyInput& in) const;
    double rateLevyByClass(const OffshoreTreatyInput& in) const;
    double rateLoadingByRoute(const OffshoreTreatyInput& in) const;
    double rateReserveByAge(const OffshoreTreatyInput& in) const;
    double rateLevy(const OffshoreTreatyInput& in) const;
    double rateLevyForPeril(const OffshoreTreatyInput& in) const;
    std::vector<std::string> validate(const OffshoreTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
