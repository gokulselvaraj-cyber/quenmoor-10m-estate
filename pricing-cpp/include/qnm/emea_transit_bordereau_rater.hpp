// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit bordereau inputs as supplied by the quoting front ends.
struct EmeaTransitBordereauInput {
    std::string bordereau_no{};
    std::string transit_ref{};
    double gross_amount{};
    std::string effective_date{};
    std::string settlement_date{};
    double deductible_amount{};
    std::string vessel_name{};
    std::string country_code{};
    double net_amount{};
    bool cancelled_flag{};
    std::string broker_ref{};
    double rate_pct{};
};

/// EmeaTransitBordereauRater reports on emea transit bordereau for the monthly bordereau.
class EmeaTransitBordereauRater {
public:
    explicit EmeaTransitBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitBordereauInput& in) const;
    double rateLevyByRoute(const EmeaTransitBordereauInput& in) const;
    double rateExcessByRoute(const EmeaTransitBordereauInput& in) const;
    double rateLevyForPeril(const EmeaTransitBordereauInput& in) const;
    double rateLoadingByAge(const EmeaTransitBordereauInput& in) const;
    std::vector<std::string> validate(const EmeaTransitBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
