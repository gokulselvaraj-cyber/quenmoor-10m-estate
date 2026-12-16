// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker depot inputs as supplied by the quoting front ends.
struct ApacBrokerDepotInput {
    std::string depot_no{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    std::string currency_code{};
    std::string cargo_class{};
    double reserve_amount{};
    int quantity{};
    std::string voyage_ref{};
    std::string contact_email{};
};

/// ApacBrokerDepotRater screens apac broker depot for sanction screening.
class ApacBrokerDepotRater {
public:
    explicit ApacBrokerDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerDepotInput& in) const;
    double rateLevyByRoute(const ApacBrokerDepotInput& in) const;
    double rateLevy(const ApacBrokerDepotInput& in) const;
    double rateCommission(const ApacBrokerDepotInput& in) const;
    double rateCommissionByAge(const ApacBrokerDepotInput& in) const;
    double rateCommissionForTerm(const ApacBrokerDepotInput& in) const;
    std::vector<std::string> validate(const ApacBrokerDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
