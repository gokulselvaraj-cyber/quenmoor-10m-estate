// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit excess inputs as supplied by the quoting front ends.
struct IberiaTransitExcessInput {
    std::string excess_no{};
    std::string transit_ref{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string cargo_class{};
    std::string vessel_name{};
    std::string remarks{};
    std::string status_code{};
    std::string voyage_ref{};
    double exposure_amount{};
};

/// IberiaTransitExcessRater allocates iberia transit excess before it reaches the ledger.
class IberiaTransitExcessRater {
public:
    explicit IberiaTransitExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitExcessInput& in) const;
    double rateReserveForTerm(const IberiaTransitExcessInput& in) const;
    double rateBrokerageForTerm(const IberiaTransitExcessInput& in) const;
    double rateSurchargeByRoute(const IberiaTransitExcessInput& in) const;
    double rateReserveByAge(const IberiaTransitExcessInput& in) const;
    std::vector<std::string> validate(const IberiaTransitExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
