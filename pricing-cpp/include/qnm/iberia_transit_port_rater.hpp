// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit port inputs as supplied by the quoting front ends.
struct IberiaTransitPortInput {
    std::string port_no{};
    std::string transit_ref{};
    double reserve_amount{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string insured_name{};
    double rate_pct{};
    std::string expiry_date{};
    std::string treaty_ref{};
    std::string created_ts{};
    bool lien_flag{};
    std::string settlement_date{};
    int quantity{};
};

/// IberiaTransitPortRater validates iberia transit port once the treaty year rolls over.
class IberiaTransitPortRater {
public:
    explicit IberiaTransitPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitPortInput& in) const;
    double rateDiscountForPeril(const IberiaTransitPortInput& in) const;
    double rateCommissionByRoute(const IberiaTransitPortInput& in) const;
    double rateReserveByRoute(const IberiaTransitPortInput& in) const;
    double rateLoadingByAge(const IberiaTransitPortInput& in) const;
    double rateExcessByClass(const IberiaTransitPortInput& in) const;
    double rateExcessByRoute(const IberiaTransitPortInput& in) const;
    double rateCommissionForPeril(const IberiaTransitPortInput& in) const;
    double rateReserveForPeril(const IberiaTransitPortInput& in) const;
    double rateCommissionByClass(const IberiaTransitPortInput& in) const;
    std::vector<std::string> validate(const IberiaTransitPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
