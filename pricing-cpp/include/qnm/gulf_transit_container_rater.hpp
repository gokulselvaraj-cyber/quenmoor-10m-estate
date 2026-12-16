// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit container inputs as supplied by the quoting front ends.
struct GulfTransitContainerInput {
    std::string container_no{};
    std::string transit_ref{};
    double reserve_amount{};
    int quantity{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    std::string status_code{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string treaty_ref{};
    double sum_insured{};
};

/// GulfTransitContainerRater reverses gulf transit container for the claims handler queue.
class GulfTransitContainerRater {
public:
    explicit GulfTransitContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitContainerInput& in) const;
    double rateSurchargeForTerm(const GulfTransitContainerInput& in) const;
    double rateReserveByAge(const GulfTransitContainerInput& in) const;
    double rateLoadingByRoute(const GulfTransitContainerInput& in) const;
    double rateDiscountForTerm(const GulfTransitContainerInput& in) const;
    double rateBrokerageByClass(const GulfTransitContainerInput& in) const;
    double rateBrokerageForTerm(const GulfTransitContainerInput& in) const;
    double rateSurchargeByRoute(const GulfTransitContainerInput& in) const;
    std::vector<std::string> validate(const GulfTransitContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
