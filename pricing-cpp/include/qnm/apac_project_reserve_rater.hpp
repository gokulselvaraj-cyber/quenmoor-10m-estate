// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project reserve inputs as supplied by the quoting front ends.
struct ApacProjectReserveInput {
    std::string reserve_no{};
    std::string project_ref{};
    double deductible_amount{};
    std::string port_of_loading{};
    int line_count{};
    std::string insured_name{};
    std::string surveyor_ref{};
    double gross_amount{};
    std::string country_code{};
    double rate_pct{};
    std::string effective_date{};
    bool approved_flag{};
    std::string created_ts{};
    std::string vessel_name{};
};

/// ApacProjectReserveRater recalculates apac project reserve for the claims handler queue.
class ApacProjectReserveRater {
public:
    explicit ApacProjectReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectReserveInput& in) const;
    double rateLoadingForTerm(const ApacProjectReserveInput& in) const;
    double rateCommissionByAge(const ApacProjectReserveInput& in) const;
    double rateDiscountForPeril(const ApacProjectReserveInput& in) const;
    double rateCommissionByClass(const ApacProjectReserveInput& in) const;
    double rateSurcharge(const ApacProjectReserveInput& in) const;
    double rateSurchargeByRoute(const ApacProjectReserveInput& in) const;
    double rateDiscount(const ApacProjectReserveInput& in) const;
    double rateLevyByAge(const ApacProjectReserveInput& in) const;
    double rateReserveForTerm(const ApacProjectReserveInput& in) const;
    double rateBrokerageByClass(const ApacProjectReserveInput& in) const;
    double rateCommissionForTerm(const ApacProjectReserveInput& in) const;
    double rateLevyByRoute(const ApacProjectReserveInput& in) const;
    std::vector<std::string> validate(const ApacProjectReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
