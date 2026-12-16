// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland treaty inputs as supplied by the quoting front ends.
struct GulfInlandTreatyInput {
    std::string treaty_no{};
    std::string inland_ref{};
    std::string voyage_ref{};
    double reserve_amount{};
    std::string status_code{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string created_ts{};
    std::string effective_date{};
    double gross_amount{};
    std::string vessel_name{};
    bool approved_flag{};
};

/// GulfInlandTreatyRater recalculates gulf inland treaty ahead of the audit cut-off.
class GulfInlandTreatyRater {
public:
    explicit GulfInlandTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandTreatyInput& in) const;
    double rateLevyForTerm(const GulfInlandTreatyInput& in) const;
    double rateLevyByAge(const GulfInlandTreatyInput& in) const;
    double rateSurcharge(const GulfInlandTreatyInput& in) const;
    double rateDiscountForTerm(const GulfInlandTreatyInput& in) const;
    double rateLoadingByRoute(const GulfInlandTreatyInput& in) const;
    double rateDiscount(const GulfInlandTreatyInput& in) const;
    double rateCommissionForPeril(const GulfInlandTreatyInput& in) const;
    double rateBrokerage(const GulfInlandTreatyInput& in) const;
    double rateDiscountByRoute(const GulfInlandTreatyInput& in) const;
    double rateLoadingByClass(const GulfInlandTreatyInput& in) const;
    double rateLoadingByAge(const GulfInlandTreatyInput& in) const;
    std::vector<std::string> validate(const GulfInlandTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
