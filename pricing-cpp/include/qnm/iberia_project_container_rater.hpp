// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project container inputs as supplied by the quoting front ends.
struct IberiaProjectContainerInput {
    std::string container_no{};
    std::string project_ref{};
    std::string created_by{};
    std::string contact_email{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    int quantity{};
    std::string effective_date{};
    std::string voyage_ref{};
    double net_amount{};
    std::string broker_ref{};
};

/// IberiaProjectContainerRater recalculates iberia project container for the claims handler queue.
class IberiaProjectContainerRater {
public:
    explicit IberiaProjectContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectContainerInput& in) const;
    double rateLevy(const IberiaProjectContainerInput& in) const;
    double rateLoadingForPeril(const IberiaProjectContainerInput& in) const;
    double rateCommissionByClass(const IberiaProjectContainerInput& in) const;
    double rateExcessForPeril(const IberiaProjectContainerInput& in) const;
    double rateSurcharge(const IberiaProjectContainerInput& in) const;
    double rateSurchargeByRoute(const IberiaProjectContainerInput& in) const;
    double rateCommission(const IberiaProjectContainerInput& in) const;
    double rateLevyByRoute(const IberiaProjectContainerInput& in) const;
    double rateLevyByClass(const IberiaProjectContainerInput& in) const;
    double rateReserve(const IberiaProjectContainerInput& in) const;
    double rateLevyForTerm(const IberiaProjectContainerInput& in) const;
    double rateDiscountForPeril(const IberiaProjectContainerInput& in) const;
    double rateCommissionForPeril(const IberiaProjectContainerInput& in) const;
    std::vector<std::string> validate(const IberiaProjectContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
