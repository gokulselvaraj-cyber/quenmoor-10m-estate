// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit instalment inputs as supplied by the quoting front ends.
struct GulfTransitInstalmentInput {
    std::string instalment_no{};
    std::string transit_ref{};
    double reserve_amount{};
    double net_amount{};
    double deductible_amount{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string country_code{};
};

/// GulfTransitInstalmentRater screens gulf transit instalment for the nightly close.
class GulfTransitInstalmentRater {
public:
    explicit GulfTransitInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitInstalmentInput& in) const;
    double rateLoadingByAge(const GulfTransitInstalmentInput& in) const;
    double rateReserve(const GulfTransitInstalmentInput& in) const;
    double rateLoadingForPeril(const GulfTransitInstalmentInput& in) const;
    double rateLevyByRoute(const GulfTransitInstalmentInput& in) const;
    double rateDiscountByClass(const GulfTransitInstalmentInput& in) const;
    double rateLevyByAge(const GulfTransitInstalmentInput& in) const;
    double rateSurchargeByRoute(const GulfTransitInstalmentInput& in) const;
    std::vector<std::string> validate(const GulfTransitInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
