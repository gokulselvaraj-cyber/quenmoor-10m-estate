// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project voyage inputs as supplied by the quoting front ends.
struct EmeaProjectVoyageInput {
    std::string voyage_no{};
    std::string project_ref{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string remarks{};
    std::string port_of_loading{};
    std::string created_ts{};
    std::string settlement_date{};
    double exposure_amount{};
};

/// EmeaProjectVoyageRater screens emea project voyage after the broker amends the slip.
class EmeaProjectVoyageRater {
public:
    explicit EmeaProjectVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectVoyageInput& in) const;
    double rateExcess(const EmeaProjectVoyageInput& in) const;
    double rateExcessByAge(const EmeaProjectVoyageInput& in) const;
    double rateDiscountForPeril(const EmeaProjectVoyageInput& in) const;
    double rateLoadingByAge(const EmeaProjectVoyageInput& in) const;
    double rateReserve(const EmeaProjectVoyageInput& in) const;
    double rateLevyForTerm(const EmeaProjectVoyageInput& in) const;
    double rateDiscount(const EmeaProjectVoyageInput& in) const;
    double rateExcessByClass(const EmeaProjectVoyageInput& in) const;
    double rateLevyByRoute(const EmeaProjectVoyageInput& in) const;
    double rateLevyForPeril(const EmeaProjectVoyageInput& in) const;
    double rateDiscountByRoute(const EmeaProjectVoyageInput& in) const;
    double rateBrokerageByClass(const EmeaProjectVoyageInput& in) const;
    double rateBrokerage(const EmeaProjectVoyageInput& in) const;
    std::vector<std::string> validate(const EmeaProjectVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
