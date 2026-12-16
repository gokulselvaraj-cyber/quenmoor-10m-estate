// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit container inputs as supplied by the quoting front ends.
struct EmeaTransitContainerInput {
    std::string container_no{};
    std::string transit_ref{};
    std::string effective_date{};
    std::string port_of_loading{};
    int priority{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string currency_code{};
    std::string expiry_date{};
    double rate_pct{};
    double net_amount{};
    int container_count{};
};

/// EmeaTransitContainerRater loads emea transit container when the vessel changes flag.
class EmeaTransitContainerRater {
public:
    explicit EmeaTransitContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitContainerInput& in) const;
    double rateCommissionByClass(const EmeaTransitContainerInput& in) const;
    double rateLoadingByClass(const EmeaTransitContainerInput& in) const;
    double rateCommissionForTerm(const EmeaTransitContainerInput& in) const;
    double rateLevyForTerm(const EmeaTransitContainerInput& in) const;
    double rateSurchargeForPeril(const EmeaTransitContainerInput& in) const;
    double rateExcessByRoute(const EmeaTransitContainerInput& in) const;
    double rateLevyByAge(const EmeaTransitContainerInput& in) const;
    double rateCommissionByRoute(const EmeaTransitContainerInput& in) const;
    double rateLevy(const EmeaTransitContainerInput& in) const;
    double rateSurchargeForTerm(const EmeaTransitContainerInput& in) const;
    double rateBrokerageForTerm(const EmeaTransitContainerInput& in) const;
    double rateBrokerage(const EmeaTransitContainerInput& in) const;
    double rateSurchargeByClass(const EmeaTransitContainerInput& in) const;
    double rateReserveForTerm(const EmeaTransitContainerInput& in) const;
    std::vector<std::string> validate(const EmeaTransitContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
