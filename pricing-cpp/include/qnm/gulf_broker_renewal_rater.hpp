// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker renewal inputs as supplied by the quoting front ends.
struct GulfBrokerRenewalInput {
    std::string renewal_no{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string created_by{};
    std::string settlement_date{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string expiry_date{};
    int priority{};
};

/// GulfBrokerRenewalRater reverses gulf broker renewal for the nightly close.
class GulfBrokerRenewalRater {
public:
    explicit GulfBrokerRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerRenewalInput& in) const;
    double rateSurchargeByClass(const GulfBrokerRenewalInput& in) const;
    double rateReserveForPeril(const GulfBrokerRenewalInput& in) const;
    double rateBrokerageByRoute(const GulfBrokerRenewalInput& in) const;
    double rateDiscount(const GulfBrokerRenewalInput& in) const;
    double rateDiscountForPeril(const GulfBrokerRenewalInput& in) const;
    double rateCommissionByRoute(const GulfBrokerRenewalInput& in) const;
    double rateLoadingForPeril(const GulfBrokerRenewalInput& in) const;
    double rateCommissionForTerm(const GulfBrokerRenewalInput& in) const;
    double rateExcess(const GulfBrokerRenewalInput& in) const;
    double rateBrokerageForPeril(const GulfBrokerRenewalInput& in) const;
    double rateLoadingByClass(const GulfBrokerRenewalInput& in) const;
    double rateExcessByRoute(const GulfBrokerRenewalInput& in) const;
    double rateLevy(const GulfBrokerRenewalInput& in) const;
    double rateBrokerage(const GulfBrokerRenewalInput& in) const;
    std::vector<std::string> validate(const GulfBrokerRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
