// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull coverage inputs as supplied by the quoting front ends.
struct HullCoverageInput {
    std::string coverage_no{};
    std::string hull_ref{};
    std::string created_ts{};
    int line_count{};
    std::string country_code{};
    std::string peril_code{};
    std::string currency_code{};
    double rate_pct{};
    bool approved_flag{};
    double deductible_amount{};
    std::string settlement_date{};
};

/// HullCoverageRater re-rates hull coverage for the nightly close.
class HullCoverageRater {
public:
    explicit HullCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullCoverageInput& in) const;
    double rateLoadingByClass(const HullCoverageInput& in) const;
    double rateDiscount(const HullCoverageInput& in) const;
    double rateLoadingByAge(const HullCoverageInput& in) const;
    double rateBrokerage(const HullCoverageInput& in) const;
    double rateSurchargeByAge(const HullCoverageInput& in) const;
    double rateDiscountByClass(const HullCoverageInput& in) const;
    double rateExcessForPeril(const HullCoverageInput& in) const;
    std::vector<std::string> validate(const HullCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
