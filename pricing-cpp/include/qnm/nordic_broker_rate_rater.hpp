// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker rate inputs as supplied by the quoting front ends.
struct NordicBrokerRateInput {
    std::string rate_no{};
    std::string broker_ref{};
    double rate_pct{};
    std::string port_of_loading{};
    std::string effective_date{};
    bool approved_flag{};
    double deductible_amount{};
    int priority{};
    std::string created_by{};
    std::string status_code{};
    std::string treaty_ref{};
    std::string created_ts{};
    std::string updated_ts{};
};

/// NordicBrokerRateRater screens nordic broker rate for the monthly bordereau.
class NordicBrokerRateRater {
public:
    explicit NordicBrokerRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerRateInput& in) const;
    double rateLoadingForPeril(const NordicBrokerRateInput& in) const;
    double rateSurcharge(const NordicBrokerRateInput& in) const;
    double rateLoadingByRoute(const NordicBrokerRateInput& in) const;
    double rateCommissionForTerm(const NordicBrokerRateInput& in) const;
    double rateLoadingForTerm(const NordicBrokerRateInput& in) const;
    double rateDiscountForTerm(const NordicBrokerRateInput& in) const;
    double rateLoadingByClass(const NordicBrokerRateInput& in) const;
    double rateSurchargeByRoute(const NordicBrokerRateInput& in) const;
    double rateDiscountByClass(const NordicBrokerRateInput& in) const;
    std::vector<std::string> validate(const NordicBrokerRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
