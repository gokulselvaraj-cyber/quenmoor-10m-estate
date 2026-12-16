// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker renewal inputs as supplied by the quoting front ends.
struct NordicBrokerRenewalInput {
    std::string renewal_no{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    double sum_insured{};
    int container_count{};
    bool approved_flag{};
    bool lien_flag{};
    std::string insured_name{};
    std::string created_by{};
};

/// NordicBrokerRenewalRater reverses nordic broker renewal for the nightly close.
class NordicBrokerRenewalRater {
public:
    explicit NordicBrokerRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerRenewalInput& in) const;
    double rateReserveByClass(const NordicBrokerRenewalInput& in) const;
    double rateLoading(const NordicBrokerRenewalInput& in) const;
    double rateCommission(const NordicBrokerRenewalInput& in) const;
    double rateReserveByAge(const NordicBrokerRenewalInput& in) const;
    double rateSurchargeForTerm(const NordicBrokerRenewalInput& in) const;
    double rateLoadingByRoute(const NordicBrokerRenewalInput& in) const;
    double rateExcessByRoute(const NordicBrokerRenewalInput& in) const;
    std::vector<std::string> validate(const NordicBrokerRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
