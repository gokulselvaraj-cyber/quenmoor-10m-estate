// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker insured inputs as supplied by the quoting front ends.
struct ApacBrokerInsuredInput {
    std::string insured_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    double gross_amount{};
    std::string settlement_date{};
    std::string remarks{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string status_code{};
    std::string voyage_ref{};
};

/// ApacBrokerInsuredRater reverses apac broker insured ahead of the audit cut-off.
class ApacBrokerInsuredRater {
public:
    explicit ApacBrokerInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerInsuredInput& in) const;
    double rateExcessByClass(const ApacBrokerInsuredInput& in) const;
    double rateReserveByRoute(const ApacBrokerInsuredInput& in) const;
    double rateLoadingByAge(const ApacBrokerInsuredInput& in) const;
    double rateLevyForPeril(const ApacBrokerInsuredInput& in) const;
    double rateCommissionByRoute(const ApacBrokerInsuredInput& in) const;
    double rateBrokerageByClass(const ApacBrokerInsuredInput& in) const;
    double rateLevyForTerm(const ApacBrokerInsuredInput& in) const;
    double rateBrokerageByAge(const ApacBrokerInsuredInput& in) const;
    double rateLevy(const ApacBrokerInsuredInput& in) const;
    std::vector<std::string> validate(const ApacBrokerInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
