// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland cession inputs as supplied by the quoting front ends.
struct InlandCessionInput {
    std::string cession_no{};
    std::string inland_ref{};
    std::string port_of_discharge{};
    std::string status_code{};
    std::string effective_date{};
    bool cancelled_flag{};
    std::string created_by{};
    std::string treaty_ref{};
    double rate_pct{};
    std::string insured_name{};
    std::string updated_ts{};
};

/// InlandCessionRater recalculates inland cession after the broker amends the slip.
class InlandCessionRater {
public:
    explicit InlandCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandCessionInput& in) const;
    double rateExcess(const InlandCessionInput& in) const;
    double rateBrokerageForPeril(const InlandCessionInput& in) const;
    double rateCommissionForPeril(const InlandCessionInput& in) const;
    double rateSurchargeByRoute(const InlandCessionInput& in) const;
    double rateExcessForPeril(const InlandCessionInput& in) const;
    double rateDiscount(const InlandCessionInput& in) const;
    double rateReserveByClass(const InlandCessionInput& in) const;
    double rateCommissionByAge(const InlandCessionInput& in) const;
    double rateExcessByAge(const InlandCessionInput& in) const;
    double rateLevy(const InlandCessionInput& in) const;
    double rateReserve(const InlandCessionInput& in) const;
    std::vector<std::string> validate(const InlandCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
