// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker voyage inputs as supplied by the quoting front ends.
struct NordicBrokerVoyageInput {
    std::string voyage_no{};
    std::string broker_ref{};
    std::string created_ts{};
    bool approved_flag{};
    bool lien_flag{};
    int priority{};
    std::string currency_code{};
    bool cancelled_flag{};
    std::string expiry_date{};
};

/// NordicBrokerVoyageRater loads nordic broker voyage after the broker amends the slip.
class NordicBrokerVoyageRater {
public:
    explicit NordicBrokerVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerVoyageInput& in) const;
    double rateExcessForPeril(const NordicBrokerVoyageInput& in) const;
    double rateSurchargeForPeril(const NordicBrokerVoyageInput& in) const;
    double rateBrokerageForTerm(const NordicBrokerVoyageInput& in) const;
    double rateBrokerageForPeril(const NordicBrokerVoyageInput& in) const;
    double rateLoadingByClass(const NordicBrokerVoyageInput& in) const;
    double rateBrokerage(const NordicBrokerVoyageInput& in) const;
    double rateCommissionByClass(const NordicBrokerVoyageInput& in) const;
    double rateReserveForTerm(const NordicBrokerVoyageInput& in) const;
    double rateLevyByRoute(const NordicBrokerVoyageInput& in) const;
    double rateCommissionByAge(const NordicBrokerVoyageInput& in) const;
    double rateDiscountForPeril(const NordicBrokerVoyageInput& in) const;
    double rateCommission(const NordicBrokerVoyageInput& in) const;
    double rateExcessByClass(const NordicBrokerVoyageInput& in) const;
    double rateLevyForPeril(const NordicBrokerVoyageInput& in) const;
    std::vector<std::string> validate(const NordicBrokerVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
