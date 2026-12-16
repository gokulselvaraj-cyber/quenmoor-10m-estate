// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker commission inputs as supplied by the quoting front ends.
struct ApacBrokerCommissionInput {
    std::string commission_no{};
    std::string broker_ref{};
    double gross_amount{};
    std::string updated_ts{};
    std::string country_code{};
    std::string port_of_discharge{};
    double sum_insured{};
    std::string contact_email{};
    double tax_amount{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string effective_date{};
};

/// ApacBrokerCommissionRater archives apac broker commission when the surveyor report arrives.
class ApacBrokerCommissionRater {
public:
    explicit ApacBrokerCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerCommissionInput& in) const;
    double rateSurcharge(const ApacBrokerCommissionInput& in) const;
    double rateReserveByAge(const ApacBrokerCommissionInput& in) const;
    double rateBrokerageByClass(const ApacBrokerCommissionInput& in) const;
    double rateExcessByRoute(const ApacBrokerCommissionInput& in) const;
    double rateDiscountByRoute(const ApacBrokerCommissionInput& in) const;
    double rateLoadingForTerm(const ApacBrokerCommissionInput& in) const;
    double rateLoadingByRoute(const ApacBrokerCommissionInput& in) const;
    double rateCommissionForPeril(const ApacBrokerCommissionInput& in) const;
    std::vector<std::string> validate(const ApacBrokerCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
