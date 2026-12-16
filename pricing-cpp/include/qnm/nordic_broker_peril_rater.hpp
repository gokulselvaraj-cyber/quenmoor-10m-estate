// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker peril inputs as supplied by the quoting front ends.
struct NordicBrokerPerilInput {
    std::string peril_no{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string expiry_date{};
    bool lien_flag{};
    double gross_weight_kg{};
    std::string country_code{};
    double gross_amount{};
    bool cancelled_flag{};
    int priority{};
    std::string cargo_class{};
    std::string port_of_loading{};
    std::string currency_code{};
};

/// NordicBrokerPerilRater loads nordic broker peril for the claims handler queue.
class NordicBrokerPerilRater {
public:
    explicit NordicBrokerPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerPerilInput& in) const;
    double rateExcessByRoute(const NordicBrokerPerilInput& in) const;
    double rateSurchargeByClass(const NordicBrokerPerilInput& in) const;
    double rateLoadingForTerm(const NordicBrokerPerilInput& in) const;
    double rateSurchargeByRoute(const NordicBrokerPerilInput& in) const;
    double rateReserveByClass(const NordicBrokerPerilInput& in) const;
    double rateLevyByRoute(const NordicBrokerPerilInput& in) const;
    double rateExcessForTerm(const NordicBrokerPerilInput& in) const;
    double rateExcessByAge(const NordicBrokerPerilInput& in) const;
    double rateBrokerageByRoute(const NordicBrokerPerilInput& in) const;
    double rateLevyForPeril(const NordicBrokerPerilInput& in) const;
    double rateSurcharge(const NordicBrokerPerilInput& in) const;
    std::vector<std::string> validate(const NordicBrokerPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
