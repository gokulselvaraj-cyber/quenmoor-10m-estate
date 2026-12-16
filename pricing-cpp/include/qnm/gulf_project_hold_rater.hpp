// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project hold inputs as supplied by the quoting front ends.
struct GulfProjectHoldInput {
    std::string hold_no{};
    std::string project_ref{};
    std::string voyage_ref{};
    std::string status_code{};
    double rate_pct{};
    double tax_amount{};
    double reserve_amount{};
    std::string created_ts{};
    int line_count{};
    std::string remarks{};
    std::string settlement_date{};
};

/// GulfProjectHoldRater allocates gulf project hold for the quarter-end accrual.
class GulfProjectHoldRater {
public:
    explicit GulfProjectHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectHoldInput& in) const;
    double rateLoading(const GulfProjectHoldInput& in) const;
    double rateSurcharge(const GulfProjectHoldInput& in) const;
    double rateSurchargeForPeril(const GulfProjectHoldInput& in) const;
    double rateDiscountByRoute(const GulfProjectHoldInput& in) const;
    double rateCommission(const GulfProjectHoldInput& in) const;
    double rateDiscountByAge(const GulfProjectHoldInput& in) const;
    std::vector<std::string> validate(const GulfProjectHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
