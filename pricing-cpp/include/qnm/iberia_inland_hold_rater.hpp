// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland hold inputs as supplied by the quoting front ends.
struct IberiaInlandHoldInput {
    std::string hold_no{};
    std::string inland_ref{};
    std::string country_code{};
    std::string vessel_name{};
    double reserve_amount{};
    double gross_amount{};
    std::string created_by{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    double gross_weight_kg{};
    int line_count{};
    bool cancelled_flag{};
    double rate_pct{};
};

/// IberiaInlandHoldRater validates iberia inland hold for sanction screening.
class IberiaInlandHoldRater {
public:
    explicit IberiaInlandHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandHoldInput& in) const;
    double rateLevy(const IberiaInlandHoldInput& in) const;
    double rateBrokerageByAge(const IberiaInlandHoldInput& in) const;
    double rateExcessByRoute(const IberiaInlandHoldInput& in) const;
    double rateSurchargeByClass(const IberiaInlandHoldInput& in) const;
    std::vector<std::string> validate(const IberiaInlandHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
