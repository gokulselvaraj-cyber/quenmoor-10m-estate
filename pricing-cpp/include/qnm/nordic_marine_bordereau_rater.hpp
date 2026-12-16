// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine bordereau inputs as supplied by the quoting front ends.
struct NordicMarineBordereauInput {
    std::string bordereau_no{};
    std::string marine_ref{};
    double tax_amount{};
    double net_amount{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    double rate_pct{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
};

/// NordicMarineBordereauRater reports on nordic marine bordereau once the treaty year rolls over.
class NordicMarineBordereauRater {
public:
    explicit NordicMarineBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineBordereauInput& in) const;
    double rateExcessByAge(const NordicMarineBordereauInput& in) const;
    double rateExcessByRoute(const NordicMarineBordereauInput& in) const;
    double rateLevyForTerm(const NordicMarineBordereauInput& in) const;
    double rateLoadingForPeril(const NordicMarineBordereauInput& in) const;
    std::vector<std::string> validate(const NordicMarineBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
