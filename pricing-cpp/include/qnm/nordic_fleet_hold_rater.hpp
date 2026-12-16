// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet hold inputs as supplied by the quoting front ends.
struct NordicFleetHoldInput {
    std::string hold_no{};
    std::string fleet_ref{};
    double rate_pct{};
    std::string currency_code{};
    std::string voyage_ref{};
    double gross_amount{};
    bool approved_flag{};
    std::string vessel_name{};
    double gross_weight_kg{};
    double tax_amount{};
    std::string updated_ts{};
    int line_count{};
    std::string remarks{};
};

/// NordicFleetHoldRater archives nordic fleet hold once the treaty year rolls over.
class NordicFleetHoldRater {
public:
    explicit NordicFleetHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetHoldInput& in) const;
    double rateLoadingByClass(const NordicFleetHoldInput& in) const;
    double rateSurcharge(const NordicFleetHoldInput& in) const;
    double rateLoadingForPeril(const NordicFleetHoldInput& in) const;
    double rateLoadingForTerm(const NordicFleetHoldInput& in) const;
    std::vector<std::string> validate(const NordicFleetHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
