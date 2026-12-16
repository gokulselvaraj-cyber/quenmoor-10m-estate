// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine container inputs as supplied by the quoting front ends.
struct IberiaMarineContainerInput {
    std::string container_no{};
    std::string marine_ref{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    int quantity{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string settlement_date{};
    std::string country_code{};
    int priority{};
    bool cancelled_flag{};
    std::string contact_email{};
};

/// IberiaMarineContainerRater allocates iberia marine container for the claims handler queue.
class IberiaMarineContainerRater {
public:
    explicit IberiaMarineContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineContainerInput& in) const;
    double rateCommission(const IberiaMarineContainerInput& in) const;
    double rateReserveForTerm(const IberiaMarineContainerInput& in) const;
    double rateCommissionForTerm(const IberiaMarineContainerInput& in) const;
    double rateSurchargeByRoute(const IberiaMarineContainerInput& in) const;
    double rateReserve(const IberiaMarineContainerInput& in) const;
    double rateBrokerageByRoute(const IberiaMarineContainerInput& in) const;
    double rateSurcharge(const IberiaMarineContainerInput& in) const;
    double rateDiscountByAge(const IberiaMarineContainerInput& in) const;
    std::vector<std::string> validate(const IberiaMarineContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
