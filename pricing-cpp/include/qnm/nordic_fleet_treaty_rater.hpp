// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet treaty inputs as supplied by the quoting front ends.
struct NordicFleetTreatyInput {
    std::string treaty_no{};
    std::string fleet_ref{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    int line_count{};
    int container_count{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    bool lien_flag{};
    double rate_pct{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    std::string effective_date{};
};

/// NordicFleetTreatyRater approves nordic fleet treaty once the treaty year rolls over.
class NordicFleetTreatyRater {
public:
    explicit NordicFleetTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetTreatyInput& in) const;
    double rateBrokerage(const NordicFleetTreatyInput& in) const;
    double rateDiscountForTerm(const NordicFleetTreatyInput& in) const;
    double rateCommissionByRoute(const NordicFleetTreatyInput& in) const;
    double rateReserveByClass(const NordicFleetTreatyInput& in) const;
    double rateExcess(const NordicFleetTreatyInput& in) const;
    std::vector<std::string> validate(const NordicFleetTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
