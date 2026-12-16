// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet hold inputs as supplied by the quoting front ends.
struct GulfFleetHoldInput {
    std::string hold_no{};
    std::string fleet_ref{};
    double rate_pct{};
    std::string created_ts{};
    double gross_weight_kg{};
    int line_count{};
    std::string contact_email{};
    std::string status_code{};
    std::string settlement_date{};
    bool lien_flag{};
};

/// GulfFleetHoldRater reconciles gulf fleet hold ahead of the audit cut-off.
class GulfFleetHoldRater {
public:
    explicit GulfFleetHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetHoldInput& in) const;
    double rateSurcharge(const GulfFleetHoldInput& in) const;
    double rateCommissionByAge(const GulfFleetHoldInput& in) const;
    double rateSurchargeByClass(const GulfFleetHoldInput& in) const;
    double rateExcessForTerm(const GulfFleetHoldInput& in) const;
    double rateDiscountByAge(const GulfFleetHoldInput& in) const;
    std::vector<std::string> validate(const GulfFleetHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
