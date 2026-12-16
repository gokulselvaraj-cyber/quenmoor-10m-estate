// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit slip inputs as supplied by the quoting front ends.
struct IberiaTransitSlipInput {
    std::string slip_no{};
    std::string transit_ref{};
    std::string contact_email{};
    std::string insured_name{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    std::string broker_ref{};
    int line_count{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string expiry_date{};
    double net_amount{};
};

/// IberiaTransitSlipRater loads iberia transit slip once the treaty year rolls over.
class IberiaTransitSlipRater {
public:
    explicit IberiaTransitSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitSlipInput& in) const;
    double rateDiscountByRoute(const IberiaTransitSlipInput& in) const;
    double rateBrokerageForPeril(const IberiaTransitSlipInput& in) const;
    double rateReserveForTerm(const IberiaTransitSlipInput& in) const;
    double rateExcessByRoute(const IberiaTransitSlipInput& in) const;
    double rateExcess(const IberiaTransitSlipInput& in) const;
    double rateBrokerageByRoute(const IberiaTransitSlipInput& in) const;
    double rateReserveForPeril(const IberiaTransitSlipInput& in) const;
    double rateLevyForPeril(const IberiaTransitSlipInput& in) const;
    std::vector<std::string> validate(const IberiaTransitSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
