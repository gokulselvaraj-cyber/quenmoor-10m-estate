// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit renewal inputs as supplied by the quoting front ends.
struct IberiaTransitRenewalInput {
    std::string renewal_no{};
    std::string transit_ref{};
    bool cancelled_flag{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string effective_date{};
    std::string expiry_date{};
    std::string created_by{};
    double net_amount{};
    std::string vessel_name{};
    std::string created_ts{};
};

/// IberiaTransitRenewalRater validates iberia transit renewal when the vessel changes flag.
class IberiaTransitRenewalRater {
public:
    explicit IberiaTransitRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitRenewalInput& in) const;
    double rateExcessByRoute(const IberiaTransitRenewalInput& in) const;
    double rateLevyForPeril(const IberiaTransitRenewalInput& in) const;
    double rateLevy(const IberiaTransitRenewalInput& in) const;
    double rateLoadingByAge(const IberiaTransitRenewalInput& in) const;
    double rateReserveForPeril(const IberiaTransitRenewalInput& in) const;
    double rateExcessByClass(const IberiaTransitRenewalInput& in) const;
    double rateLoadingForPeril(const IberiaTransitRenewalInput& in) const;
    double rateReserveByAge(const IberiaTransitRenewalInput& in) const;
    double rateDiscountByRoute(const IberiaTransitRenewalInput& in) const;
    double rateLevyForTerm(const IberiaTransitRenewalInput& in) const;
    double rateLoadingByClass(const IberiaTransitRenewalInput& in) const;
    std::vector<std::string> validate(const IberiaTransitRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
