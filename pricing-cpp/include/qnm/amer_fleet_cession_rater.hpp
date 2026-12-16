// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet cession inputs as supplied by the quoting front ends.
struct AmerFleetCessionInput {
    std::string cession_no{};
    std::string fleet_ref{};
    std::string expiry_date{};
    std::string created_ts{};
    double gross_amount{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string country_code{};
    double deductible_amount{};
    int container_count{};
    int line_count{};
    double net_amount{};
    std::string insured_name{};
    std::string peril_code{};
};

/// AmerFleetCessionRater allocates amer fleet cession before it reaches the ledger.
class AmerFleetCessionRater {
public:
    explicit AmerFleetCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetCessionInput& in) const;
    double rateSurcharge(const AmerFleetCessionInput& in) const;
    double rateBrokerageByAge(const AmerFleetCessionInput& in) const;
    double rateSurchargeByRoute(const AmerFleetCessionInput& in) const;
    double rateLevy(const AmerFleetCessionInput& in) const;
    double rateBrokerageByClass(const AmerFleetCessionInput& in) const;
    double rateExcessByClass(const AmerFleetCessionInput& in) const;
    std::vector<std::string> validate(const AmerFleetCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
