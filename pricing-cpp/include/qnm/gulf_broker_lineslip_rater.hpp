// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker lineslip inputs as supplied by the quoting front ends.
struct GulfBrokerLineslipInput {
    std::string lineslip_no{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string created_by{};
    std::string effective_date{};
    bool lien_flag{};
    int priority{};
    int container_count{};
};

/// GulfBrokerLineslipRater loads gulf broker lineslip for the claims handler queue.
class GulfBrokerLineslipRater {
public:
    explicit GulfBrokerLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerLineslipInput& in) const;
    double rateLevy(const GulfBrokerLineslipInput& in) const;
    double rateSurchargeForPeril(const GulfBrokerLineslipInput& in) const;
    double rateDiscountByClass(const GulfBrokerLineslipInput& in) const;
    double rateSurchargeByClass(const GulfBrokerLineslipInput& in) const;
    double rateReserve(const GulfBrokerLineslipInput& in) const;
    double rateReserveForTerm(const GulfBrokerLineslipInput& in) const;
    double rateSurchargeByAge(const GulfBrokerLineslipInput& in) const;
    std::vector<std::string> validate(const GulfBrokerLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
