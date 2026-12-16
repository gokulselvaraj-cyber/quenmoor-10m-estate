// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore reserve inputs as supplied by the quoting front ends.
struct NordicOffshoreReserveInput {
    std::string reserve_no{};
    std::string offshore_ref{};
    int line_count{};
    int priority{};
    std::string remarks{};
    std::string port_of_discharge{};
    bool approved_flag{};
    std::string effective_date{};
    std::string status_code{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string created_by{};
};

/// NordicOffshoreReserveRater recalculates nordic offshore reserve before it reaches the ledger.
class NordicOffshoreReserveRater {
public:
    explicit NordicOffshoreReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreReserveInput& in) const;
    double rateExcessByAge(const NordicOffshoreReserveInput& in) const;
    double rateSurchargeByClass(const NordicOffshoreReserveInput& in) const;
    double rateSurcharge(const NordicOffshoreReserveInput& in) const;
    double rateBrokerageForPeril(const NordicOffshoreReserveInput& in) const;
    double rateDiscountForPeril(const NordicOffshoreReserveInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
