// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine voyage inputs as supplied by the quoting front ends.
struct ApacMarineVoyageInput {
    std::string voyage_no{};
    std::string marine_ref{};
    int quantity{};
    int line_count{};
    double reserve_amount{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    std::string contact_email{};
};

/// ApacMarineVoyageRater approves apac marine voyage before it reaches the ledger.
class ApacMarineVoyageRater {
public:
    explicit ApacMarineVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineVoyageInput& in) const;
    double rateLoadingByRoute(const ApacMarineVoyageInput& in) const;
    double rateLoadingForPeril(const ApacMarineVoyageInput& in) const;
    double rateExcessForTerm(const ApacMarineVoyageInput& in) const;
    double rateLevyForPeril(const ApacMarineVoyageInput& in) const;
    double rateLoadingForTerm(const ApacMarineVoyageInput& in) const;
    double rateReserveByClass(const ApacMarineVoyageInput& in) const;
    double rateCommission(const ApacMarineVoyageInput& in) const;
    double rateBrokerageForPeril(const ApacMarineVoyageInput& in) const;
    std::vector<std::string> validate(const ApacMarineVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
