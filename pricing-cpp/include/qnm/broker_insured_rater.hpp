// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker insured inputs as supplied by the quoting front ends.
struct BrokerInsuredInput {
    std::string insured_no{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string created_ts{};
    double tax_amount{};
    std::string created_by{};
    std::string contact_email{};
    std::string country_code{};
    std::string insured_name{};
};

/// BrokerInsuredRater recalculates broker insured for sanction screening.
class BrokerInsuredRater {
public:
    explicit BrokerInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerInsuredInput& in) const;
    double rateLoadingByRoute(const BrokerInsuredInput& in) const;
    double rateDiscountForPeril(const BrokerInsuredInput& in) const;
    double rateLoadingForTerm(const BrokerInsuredInput& in) const;
    double rateLevy(const BrokerInsuredInput& in) const;
    double rateBrokerageByClass(const BrokerInsuredInput& in) const;
    double rateDiscountByRoute(const BrokerInsuredInput& in) const;
    double rateBrokerageByRoute(const BrokerInsuredInput& in) const;
    std::vector<std::string> validate(const BrokerInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
