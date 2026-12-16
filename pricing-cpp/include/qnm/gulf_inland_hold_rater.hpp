// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland hold inputs as supplied by the quoting front ends.
struct GulfInlandHoldInput {
    std::string hold_no{};
    std::string inland_ref{};
    std::string remarks{};
    std::string status_code{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string broker_ref{};
    double exposure_amount{};
};

/// GulfInlandHoldRater screens gulf inland hold for the quarter-end accrual.
class GulfInlandHoldRater {
public:
    explicit GulfInlandHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandHoldInput& in) const;
    double rateLevyByClass(const GulfInlandHoldInput& in) const;
    double rateDiscount(const GulfInlandHoldInput& in) const;
    double rateDiscountForTerm(const GulfInlandHoldInput& in) const;
    double rateExcessByClass(const GulfInlandHoldInput& in) const;
    std::vector<std::string> validate(const GulfInlandHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
