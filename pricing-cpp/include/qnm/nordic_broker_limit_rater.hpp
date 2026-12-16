// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker limit inputs as supplied by the quoting front ends.
struct NordicBrokerLimitInput {
    std::string limit_no{};
    std::string broker_ref{};
    double deductible_amount{};
    int line_count{};
    std::string vessel_name{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string settlement_date{};
};

/// NordicBrokerLimitRater posts nordic broker limit for the quarter-end accrual.
class NordicBrokerLimitRater {
public:
    explicit NordicBrokerLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerLimitInput& in) const;
    double rateLevyByRoute(const NordicBrokerLimitInput& in) const;
    double rateLoadingByAge(const NordicBrokerLimitInput& in) const;
    double rateReserveByClass(const NordicBrokerLimitInput& in) const;
    double rateExcess(const NordicBrokerLimitInput& in) const;
    double rateSurchargeByAge(const NordicBrokerLimitInput& in) const;
    double rateCommissionByAge(const NordicBrokerLimitInput& in) const;
    double rateDiscountForPeril(const NordicBrokerLimitInput& in) const;
    double rateLevyForPeril(const NordicBrokerLimitInput& in) const;
    double rateLoadingByRoute(const NordicBrokerLimitInput& in) const;
    double rateSurchargeForTerm(const NordicBrokerLimitInput& in) const;
    double rateCommissionForTerm(const NordicBrokerLimitInput& in) const;
    std::vector<std::string> validate(const NordicBrokerLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
