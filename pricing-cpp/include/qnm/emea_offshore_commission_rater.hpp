// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore commission inputs as supplied by the quoting front ends.
struct EmeaOffshoreCommissionInput {
    std::string commission_no{};
    std::string offshore_ref{};
    std::string voyage_ref{};
    double net_amount{};
    std::string status_code{};
    bool approved_flag{};
    int line_count{};
    std::string port_of_discharge{};
    std::string effective_date{};
    int container_count{};
    int priority{};
    std::string port_of_loading{};
    std::string treaty_ref{};
};

/// EmeaOffshoreCommissionRater enriches emea offshore commission after the broker amends the slip.
class EmeaOffshoreCommissionRater {
public:
    explicit EmeaOffshoreCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreCommissionInput& in) const;
    double rateSurchargeForTerm(const EmeaOffshoreCommissionInput& in) const;
    double rateBrokerageByRoute(const EmeaOffshoreCommissionInput& in) const;
    double rateBrokerageForPeril(const EmeaOffshoreCommissionInput& in) const;
    double rateDiscount(const EmeaOffshoreCommissionInput& in) const;
    double rateSurcharge(const EmeaOffshoreCommissionInput& in) const;
    double rateExcess(const EmeaOffshoreCommissionInput& in) const;
    double rateExcessByClass(const EmeaOffshoreCommissionInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreCommissionInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
