// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker binder inputs as supplied by the quoting front ends.
struct NordicBrokerBinderInput {
    std::string binder_no{};
    std::string broker_ref{};
    bool lien_flag{};
    bool cancelled_flag{};
    std::string remarks{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    std::string cargo_class{};
    std::string insured_name{};
    double gross_amount{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string country_code{};
};

/// NordicBrokerBinderRater loads nordic broker binder for the quarter-end accrual.
class NordicBrokerBinderRater {
public:
    explicit NordicBrokerBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerBinderInput& in) const;
    double rateDiscount(const NordicBrokerBinderInput& in) const;
    double rateLoadingByAge(const NordicBrokerBinderInput& in) const;
    double rateReserveByAge(const NordicBrokerBinderInput& in) const;
    double rateLevyByClass(const NordicBrokerBinderInput& in) const;
    double rateLoadingByClass(const NordicBrokerBinderInput& in) const;
    double rateExcessByRoute(const NordicBrokerBinderInput& in) const;
    double rateSurchargeForPeril(const NordicBrokerBinderInput& in) const;
    double rateExcess(const NordicBrokerBinderInput& in) const;
    double rateLevyForPeril(const NordicBrokerBinderInput& in) const;
    double rateCommissionByClass(const NordicBrokerBinderInput& in) const;
    double rateExcessForPeril(const NordicBrokerBinderInput& in) const;
    double rateBrokerageByRoute(const NordicBrokerBinderInput& in) const;
    std::vector<std::string> validate(const NordicBrokerBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
