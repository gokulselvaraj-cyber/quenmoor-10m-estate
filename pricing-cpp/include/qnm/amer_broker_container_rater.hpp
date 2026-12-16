// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker container inputs as supplied by the quoting front ends.
struct AmerBrokerContainerInput {
    std::string container_no{};
    std::string broker_ref{};
    double gross_amount{};
    std::string expiry_date{};
    std::string settlement_date{};
    double sum_insured{};
    std::string peril_code{};
    int priority{};
    std::string effective_date{};
    std::string cargo_class{};
    std::string country_code{};
    bool lien_flag{};
    int container_count{};
    std::string contact_email{};
};

/// AmerBrokerContainerRater posts amer broker container so finance can reconcile.
class AmerBrokerContainerRater {
public:
    explicit AmerBrokerContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerContainerInput& in) const;
    double rateCommissionForPeril(const AmerBrokerContainerInput& in) const;
    double rateBrokerage(const AmerBrokerContainerInput& in) const;
    double rateCommissionByRoute(const AmerBrokerContainerInput& in) const;
    double rateReserveByAge(const AmerBrokerContainerInput& in) const;
    double rateExcess(const AmerBrokerContainerInput& in) const;
    double rateSurchargeForPeril(const AmerBrokerContainerInput& in) const;
    std::vector<std::string> validate(const AmerBrokerContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
