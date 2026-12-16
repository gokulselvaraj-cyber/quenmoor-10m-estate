// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker cession inputs as supplied by the quoting front ends.
struct ApacBrokerCessionInput {
    std::string cession_no{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string created_ts{};
    std::string peril_code{};
    bool lien_flag{};
    std::string insured_name{};
    double net_amount{};
    double rate_pct{};
    double deductible_amount{};
};

/// ApacBrokerCessionRater re-rates apac broker cession when the vessel changes flag.
class ApacBrokerCessionRater {
public:
    explicit ApacBrokerCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerCessionInput& in) const;
    double rateCommissionForPeril(const ApacBrokerCessionInput& in) const;
    double rateDiscountByAge(const ApacBrokerCessionInput& in) const;
    double rateSurcharge(const ApacBrokerCessionInput& in) const;
    double rateLoading(const ApacBrokerCessionInput& in) const;
    double rateReserveForTerm(const ApacBrokerCessionInput& in) const;
    double rateExcessForTerm(const ApacBrokerCessionInput& in) const;
    std::vector<std::string> validate(const ApacBrokerCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
