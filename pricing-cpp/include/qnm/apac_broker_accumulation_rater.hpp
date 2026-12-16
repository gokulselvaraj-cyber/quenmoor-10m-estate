// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker accumulation inputs as supplied by the quoting front ends.
struct ApacBrokerAccumulationInput {
    std::string accumulation_no{};
    std::string broker_ref{};
    std::string insured_name{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string contact_email{};
    double deductible_amount{};
    double net_amount{};
    std::string voyage_ref{};
};

/// ApacBrokerAccumulationRater posts apac broker accumulation when the surveyor report arrives.
class ApacBrokerAccumulationRater {
public:
    explicit ApacBrokerAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerAccumulationInput& in) const;
    double rateReserveByClass(const ApacBrokerAccumulationInput& in) const;
    double rateLevyForPeril(const ApacBrokerAccumulationInput& in) const;
    double rateSurcharge(const ApacBrokerAccumulationInput& in) const;
    double rateLoading(const ApacBrokerAccumulationInput& in) const;
    double rateSurchargeForTerm(const ApacBrokerAccumulationInput& in) const;
    double rateSurchargeByClass(const ApacBrokerAccumulationInput& in) const;
    double rateCommission(const ApacBrokerAccumulationInput& in) const;
    std::vector<std::string> validate(const ApacBrokerAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
