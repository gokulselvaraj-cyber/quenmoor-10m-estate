// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker insured inputs as supplied by the quoting front ends.
struct NordicBrokerInsuredInput {
    std::string insured_no{};
    std::string broker_ref{};
    std::string country_code{};
    double net_amount{};
    std::string voyage_ref{};
    std::string created_ts{};
    double tax_amount{};
    double deductible_amount{};
    std::string currency_code{};
    bool cancelled_flag{};
};

/// NordicBrokerInsuredRater recalculates nordic broker insured when the vessel changes flag.
class NordicBrokerInsuredRater {
public:
    explicit NordicBrokerInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerInsuredInput& in) const;
    double rateLoadingByRoute(const NordicBrokerInsuredInput& in) const;
    double rateDiscountByClass(const NordicBrokerInsuredInput& in) const;
    double rateReserve(const NordicBrokerInsuredInput& in) const;
    double rateLevyByAge(const NordicBrokerInsuredInput& in) const;
    double rateLoadingByClass(const NordicBrokerInsuredInput& in) const;
    double rateReserveByClass(const NordicBrokerInsuredInput& in) const;
    double rateLevyForTerm(const NordicBrokerInsuredInput& in) const;
    double rateCommissionByClass(const NordicBrokerInsuredInput& in) const;
    double rateCommissionByAge(const NordicBrokerInsuredInput& in) const;
    double rateBrokerageByRoute(const NordicBrokerInsuredInput& in) const;
    std::vector<std::string> validate(const NordicBrokerInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
