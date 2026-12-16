// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker instalment inputs as supplied by the quoting front ends.
struct BrokerInstalmentInput {
    std::string instalment_no{};
    std::string broker_ref{};
    int quantity{};
    std::string updated_ts{};
    double gross_amount{};
    std::string currency_code{};
    std::string created_ts{};
    std::string created_by{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string treaty_ref{};
    int line_count{};
    double deductible_amount{};
    int container_count{};
};

/// BrokerInstalmentRater reverses broker instalment for the nightly close.
class BrokerInstalmentRater {
public:
    explicit BrokerInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerInstalmentInput& in) const;
    double rateSurchargeByAge(const BrokerInstalmentInput& in) const;
    double rateReserveByAge(const BrokerInstalmentInput& in) const;
    double rateBrokerageForTerm(const BrokerInstalmentInput& in) const;
    double rateBrokerageByClass(const BrokerInstalmentInput& in) const;
    std::vector<std::string> validate(const BrokerInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
