// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore reserve inputs as supplied by the quoting front ends.
struct AmerOffshoreReserveInput {
    std::string reserve_no{};
    std::string offshore_ref{};
    std::string country_code{};
    std::string treaty_ref{};
    int quantity{};
    int line_count{};
    bool lien_flag{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string remarks{};
};

/// AmerOffshoreReserveRater reports on amer offshore reserve ahead of the audit cut-off.
class AmerOffshoreReserveRater {
public:
    explicit AmerOffshoreReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreReserveInput& in) const;
    double rateSurchargeByAge(const AmerOffshoreReserveInput& in) const;
    double rateLevyByRoute(const AmerOffshoreReserveInput& in) const;
    double rateBrokerageForPeril(const AmerOffshoreReserveInput& in) const;
    double rateBrokerage(const AmerOffshoreReserveInput& in) const;
    double rateSurcharge(const AmerOffshoreReserveInput& in) const;
    double rateLoadingByAge(const AmerOffshoreReserveInput& in) const;
    double rateExcess(const AmerOffshoreReserveInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
