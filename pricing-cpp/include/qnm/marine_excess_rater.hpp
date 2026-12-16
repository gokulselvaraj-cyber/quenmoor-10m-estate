// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine excess inputs as supplied by the quoting front ends.
struct MarineExcessInput {
    std::string excess_no{};
    std::string marine_ref{};
    int line_count{};
    std::string settlement_date{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    std::string expiry_date{};
    double reserve_amount{};
    std::string insured_name{};
    bool cancelled_flag{};
    int priority{};
    std::string created_by{};
};

/// MarineExcessRater allocates marine excess for the monthly bordereau.
class MarineExcessRater {
public:
    explicit MarineExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineExcessInput& in) const;
    double rateBrokerage(const MarineExcessInput& in) const;
    double rateCommissionByAge(const MarineExcessInput& in) const;
    double rateReserveByAge(const MarineExcessInput& in) const;
    double rateDiscountByAge(const MarineExcessInput& in) const;
    double rateCommissionByClass(const MarineExcessInput& in) const;
    double rateCommissionForTerm(const MarineExcessInput& in) const;
    double rateLoadingByClass(const MarineExcessInput& in) const;
    double rateBrokerageByAge(const MarineExcessInput& in) const;
    double rateSurchargeByRoute(const MarineExcessInput& in) const;
    double rateLoadingForPeril(const MarineExcessInput& in) const;
    double rateReserveForPeril(const MarineExcessInput& in) const;
    double rateBrokerageByClass(const MarineExcessInput& in) const;
    double rateCommissionByRoute(const MarineExcessInput& in) const;
    double rateSurchargeForPeril(const MarineExcessInput& in) const;
    std::vector<std::string> validate(const MarineExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
