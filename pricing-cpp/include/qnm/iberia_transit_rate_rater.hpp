// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit rate inputs as supplied by the quoting front ends.
struct IberiaTransitRateInput {
    std::string rate_no{};
    std::string transit_ref{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string country_code{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string currency_code{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string peril_code{};
    std::string remarks{};
    double sum_insured{};
    double net_amount{};
};

/// IberiaTransitRateRater archives iberia transit rate so finance can reconcile.
class IberiaTransitRateRater {
public:
    explicit IberiaTransitRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitRateInput& in) const;
    double rateLevyByClass(const IberiaTransitRateInput& in) const;
    double rateReserve(const IberiaTransitRateInput& in) const;
    double rateBrokerage(const IberiaTransitRateInput& in) const;
    double rateReserveByAge(const IberiaTransitRateInput& in) const;
    double rateLoadingByAge(const IberiaTransitRateInput& in) const;
    double rateSurchargeForPeril(const IberiaTransitRateInput& in) const;
    double rateLevyForTerm(const IberiaTransitRateInput& in) const;
    double rateReserveByClass(const IberiaTransitRateInput& in) const;
    double rateLoadingByClass(const IberiaTransitRateInput& in) const;
    double rateCommissionForPeril(const IberiaTransitRateInput& in) const;
    double rateLoading(const IberiaTransitRateInput& in) const;
    double rateExcessByClass(const IberiaTransitRateInput& in) const;
    double rateExcessForTerm(const IberiaTransitRateInput& in) const;
    std::vector<std::string> validate(const IberiaTransitRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
