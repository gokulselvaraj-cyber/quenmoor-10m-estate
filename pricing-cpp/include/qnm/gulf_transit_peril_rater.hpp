// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit peril inputs as supplied by the quoting front ends.
struct GulfTransitPerilInput {
    std::string peril_no{};
    std::string transit_ref{};
    std::string expiry_date{};
    std::string insured_name{};
    int priority{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string status_code{};
    std::string port_of_discharge{};
    bool approved_flag{};
    std::string port_of_loading{};
};

/// GulfTransitPerilRater flags gulf transit peril once the treaty year rolls over.
class GulfTransitPerilRater {
public:
    explicit GulfTransitPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitPerilInput& in) const;
    double rateBrokerageForTerm(const GulfTransitPerilInput& in) const;
    double rateSurcharge(const GulfTransitPerilInput& in) const;
    double rateReserveByAge(const GulfTransitPerilInput& in) const;
    double rateExcess(const GulfTransitPerilInput& in) const;
    double rateCommissionByRoute(const GulfTransitPerilInput& in) const;
    double rateReserveForTerm(const GulfTransitPerilInput& in) const;
    double rateLevyByRoute(const GulfTransitPerilInput& in) const;
    double rateReserveByClass(const GulfTransitPerilInput& in) const;
    double rateDiscountForPeril(const GulfTransitPerilInput& in) const;
    double rateSurchargeByAge(const GulfTransitPerilInput& in) const;
    double rateLevyForTerm(const GulfTransitPerilInput& in) const;
    double rateLoadingByClass(const GulfTransitPerilInput& in) const;
    std::vector<std::string> validate(const GulfTransitPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
