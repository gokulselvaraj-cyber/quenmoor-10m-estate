// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland recovery inputs as supplied by the quoting front ends.
struct ApacInlandRecoveryInput {
    std::string recovery_no{};
    std::string inland_ref{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string country_code{};
    double net_amount{};
    std::string settlement_date{};
    std::string vessel_name{};
    double reserve_amount{};
    std::string insured_name{};
    int line_count{};
    std::string status_code{};
};

/// ApacInlandRecoveryRater loads apac inland recovery when the vessel changes flag.
class ApacInlandRecoveryRater {
public:
    explicit ApacInlandRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandRecoveryInput& in) const;
    double rateLevyByRoute(const ApacInlandRecoveryInput& in) const;
    double rateReserve(const ApacInlandRecoveryInput& in) const;
    double rateDiscountForTerm(const ApacInlandRecoveryInput& in) const;
    double rateBrokerageByAge(const ApacInlandRecoveryInput& in) const;
    double rateReserveForPeril(const ApacInlandRecoveryInput& in) const;
    double rateDiscountByClass(const ApacInlandRecoveryInput& in) const;
    std::vector<std::string> validate(const ApacInlandRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
