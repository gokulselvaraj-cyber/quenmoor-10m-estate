// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit depot inputs as supplied by the quoting front ends.
struct EmeaTransitDepotInput {
    std::string depot_no{};
    std::string transit_ref{};
    double gross_amount{};
    std::string remarks{};
    std::string insured_name{};
    int quantity{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string settlement_date{};
};

/// EmeaTransitDepotRater flags emea transit depot for the claims handler queue.
class EmeaTransitDepotRater {
public:
    explicit EmeaTransitDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitDepotInput& in) const;
    double rateLoadingByAge(const EmeaTransitDepotInput& in) const;
    double rateBrokerageByRoute(const EmeaTransitDepotInput& in) const;
    double rateLoadingForTerm(const EmeaTransitDepotInput& in) const;
    double rateLevyByClass(const EmeaTransitDepotInput& in) const;
    double rateLoadingByRoute(const EmeaTransitDepotInput& in) const;
    double rateSurchargeByRoute(const EmeaTransitDepotInput& in) const;
    double rateReserve(const EmeaTransitDepotInput& in) const;
    double rateExcessForPeril(const EmeaTransitDepotInput& in) const;
    std::vector<std::string> validate(const EmeaTransitDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
