// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore reserve inputs as supplied by the quoting front ends.
struct ApacOffshoreReserveInput {
    std::string reserve_no{};
    std::string offshore_ref{};
    std::string country_code{};
    std::string created_by{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    std::string remarks{};
    bool approved_flag{};
    std::string insured_name{};
    int line_count{};
    double rate_pct{};
    std::string effective_date{};
    std::string surveyor_ref{};
};

/// ApacOffshoreReserveRater reverses apac offshore reserve for the quarter-end accrual.
class ApacOffshoreReserveRater {
public:
    explicit ApacOffshoreReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreReserveInput& in) const;
    double rateSurchargeForPeril(const ApacOffshoreReserveInput& in) const;
    double rateCommissionByRoute(const ApacOffshoreReserveInput& in) const;
    double rateLevyByClass(const ApacOffshoreReserveInput& in) const;
    double rateCommissionByClass(const ApacOffshoreReserveInput& in) const;
    double rateCommissionByAge(const ApacOffshoreReserveInput& in) const;
    double rateDiscountByAge(const ApacOffshoreReserveInput& in) const;
    double rateLevyForPeril(const ApacOffshoreReserveInput& in) const;
    double rateCommissionForPeril(const ApacOffshoreReserveInput& in) const;
    double rateCommissionForTerm(const ApacOffshoreReserveInput& in) const;
    double rateLoadingForTerm(const ApacOffshoreReserveInput& in) const;
    double rateLoadingByClass(const ApacOffshoreReserveInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
