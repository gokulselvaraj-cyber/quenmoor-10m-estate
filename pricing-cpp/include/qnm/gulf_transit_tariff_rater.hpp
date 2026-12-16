// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit tariff inputs as supplied by the quoting front ends.
struct GulfTransitTariffInput {
    std::string tariff_no{};
    std::string transit_ref{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    std::string created_by{};
    int container_count{};
    bool cancelled_flag{};
    double net_amount{};
    std::string effective_date{};
    double reserve_amount{};
    double sum_insured{};
    int quantity{};
    std::string port_of_loading{};
};

/// GulfTransitTariffRater reverses gulf transit tariff for the claims handler queue.
class GulfTransitTariffRater {
public:
    explicit GulfTransitTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitTariffInput& in) const;
    double rateDiscountByRoute(const GulfTransitTariffInput& in) const;
    double rateReserveByRoute(const GulfTransitTariffInput& in) const;
    double rateCommissionByRoute(const GulfTransitTariffInput& in) const;
    double rateBrokerageByClass(const GulfTransitTariffInput& in) const;
    double rateDiscount(const GulfTransitTariffInput& in) const;
    double rateLoadingByClass(const GulfTransitTariffInput& in) const;
    double rateExcessForTerm(const GulfTransitTariffInput& in) const;
    std::vector<std::string> validate(const GulfTransitTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
