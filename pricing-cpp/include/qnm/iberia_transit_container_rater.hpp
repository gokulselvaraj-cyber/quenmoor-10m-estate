// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit container inputs as supplied by the quoting front ends.
struct IberiaTransitContainerInput {
    std::string container_no{};
    std::string transit_ref{};
    std::string country_code{};
    double tax_amount{};
    int priority{};
    int container_count{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string port_of_loading{};
};

/// IberiaTransitContainerRater enriches iberia transit container for the monthly bordereau.
class IberiaTransitContainerRater {
public:
    explicit IberiaTransitContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitContainerInput& in) const;
    double rateDiscountByAge(const IberiaTransitContainerInput& in) const;
    double rateDiscountByClass(const IberiaTransitContainerInput& in) const;
    double rateLoadingForTerm(const IberiaTransitContainerInput& in) const;
    double rateSurcharge(const IberiaTransitContainerInput& in) const;
    double rateReserveForPeril(const IberiaTransitContainerInput& in) const;
    double rateDiscountByRoute(const IberiaTransitContainerInput& in) const;
    double rateLevyByAge(const IberiaTransitContainerInput& in) const;
    double rateLoading(const IberiaTransitContainerInput& in) const;
    double rateLevyForPeril(const IberiaTransitContainerInput& in) const;
    double rateLevy(const IberiaTransitContainerInput& in) const;
    std::vector<std::string> validate(const IberiaTransitContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
