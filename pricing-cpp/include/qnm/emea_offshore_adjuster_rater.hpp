// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore adjuster inputs as supplied by the quoting front ends.
struct EmeaOffshoreAdjusterInput {
    std::string adjuster_no{};
    std::string offshore_ref{};
    int container_count{};
    double rate_pct{};
    std::string insured_name{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string updated_ts{};
    double gross_amount{};
    std::string currency_code{};
    double net_amount{};
};

/// EmeaOffshoreAdjusterRater validates emea offshore adjuster for the quarter-end accrual.
class EmeaOffshoreAdjusterRater {
public:
    explicit EmeaOffshoreAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreAdjusterInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreAdjusterInput& in) const;
    double rateLevy(const EmeaOffshoreAdjusterInput& in) const;
    double rateCommissionForPeril(const EmeaOffshoreAdjusterInput& in) const;
    double rateDiscountByClass(const EmeaOffshoreAdjusterInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
