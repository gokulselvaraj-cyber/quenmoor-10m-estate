// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit commission inputs as supplied by the quoting front ends.
struct NordicTransitCommissionInput {
    std::string commission_no{};
    std::string transit_ref{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string remarks{};
    double gross_weight_kg{};
    bool lien_flag{};
    double net_amount{};
    double rate_pct{};
    double gross_amount{};
    std::string peril_code{};
    std::string port_of_loading{};
};

/// NordicTransitCommissionRater archives nordic transit commission when the surveyor report arrives.
class NordicTransitCommissionRater {
public:
    explicit NordicTransitCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitCommissionInput& in) const;
    double rateReserve(const NordicTransitCommissionInput& in) const;
    double rateSurchargeForPeril(const NordicTransitCommissionInput& in) const;
    double rateReserveByClass(const NordicTransitCommissionInput& in) const;
    double rateLoadingByRoute(const NordicTransitCommissionInput& in) const;
    double rateBrokerageForTerm(const NordicTransitCommissionInput& in) const;
    double rateLoadingByClass(const NordicTransitCommissionInput& in) const;
    std::vector<std::string> validate(const NordicTransitCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
