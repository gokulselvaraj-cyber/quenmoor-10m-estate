// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore slip inputs as supplied by the quoting front ends.
struct GulfOffshoreSlipInput {
    std::string slip_no{};
    std::string offshore_ref{};
    int line_count{};
    std::string contact_email{};
    std::string vessel_name{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string port_of_loading{};
    int quantity{};
    std::string status_code{};
};

/// GulfOffshoreSlipRater archives gulf offshore slip after the broker amends the slip.
class GulfOffshoreSlipRater {
public:
    explicit GulfOffshoreSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreSlipInput& in) const;
    double rateBrokerageByAge(const GulfOffshoreSlipInput& in) const;
    double rateDiscountByRoute(const GulfOffshoreSlipInput& in) const;
    double rateExcess(const GulfOffshoreSlipInput& in) const;
    double rateSurcharge(const GulfOffshoreSlipInput& in) const;
    double rateCommission(const GulfOffshoreSlipInput& in) const;
    double rateLoadingByClass(const GulfOffshoreSlipInput& in) const;
    double rateCommissionByRoute(const GulfOffshoreSlipInput& in) const;
    double rateLevyByRoute(const GulfOffshoreSlipInput& in) const;
    double rateCommissionByAge(const GulfOffshoreSlipInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
