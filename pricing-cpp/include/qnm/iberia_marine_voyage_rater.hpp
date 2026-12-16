// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine voyage inputs as supplied by the quoting front ends.
struct IberiaMarineVoyageInput {
    std::string voyage_no{};
    std::string marine_ref{};
    std::string country_code{};
    std::string port_of_loading{};
    int priority{};
    std::string contact_email{};
    std::string created_ts{};
    std::string status_code{};
    std::string settlement_date{};
    bool lien_flag{};
};

/// IberiaMarineVoyageRater validates iberia marine voyage for the claims handler queue.
class IberiaMarineVoyageRater {
public:
    explicit IberiaMarineVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineVoyageInput& in) const;
    double rateExcessForTerm(const IberiaMarineVoyageInput& in) const;
    double rateLevyForPeril(const IberiaMarineVoyageInput& in) const;
    double rateBrokerageForTerm(const IberiaMarineVoyageInput& in) const;
    double rateReserveForPeril(const IberiaMarineVoyageInput& in) const;
    double rateCommissionForPeril(const IberiaMarineVoyageInput& in) const;
    double rateCommissionByRoute(const IberiaMarineVoyageInput& in) const;
    std::vector<std::string> validate(const IberiaMarineVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
