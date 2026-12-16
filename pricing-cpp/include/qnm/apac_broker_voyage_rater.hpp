// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker voyage inputs as supplied by the quoting front ends.
struct ApacBrokerVoyageInput {
    std::string voyage_no{};
    std::string broker_ref{};
    std::string peril_code{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string effective_date{};
    double reserve_amount{};
    std::string created_ts{};
    std::string settlement_date{};
    std::string port_of_loading{};
    int line_count{};
    std::string cargo_class{};
    double tax_amount{};
};

/// ApacBrokerVoyageRater allocates apac broker voyage for the claims handler queue.
class ApacBrokerVoyageRater {
public:
    explicit ApacBrokerVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerVoyageInput& in) const;
    double rateLoading(const ApacBrokerVoyageInput& in) const;
    double rateSurchargeByRoute(const ApacBrokerVoyageInput& in) const;
    double rateLoadingForPeril(const ApacBrokerVoyageInput& in) const;
    double rateSurchargeForPeril(const ApacBrokerVoyageInput& in) const;
    double rateLevyForPeril(const ApacBrokerVoyageInput& in) const;
    std::vector<std::string> validate(const ApacBrokerVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
