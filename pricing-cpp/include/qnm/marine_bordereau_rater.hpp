// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine bordereau inputs as supplied by the quoting front ends.
struct MarineBordereauInput {
    std::string bordereau_no{};
    std::string marine_ref{};
    int priority{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string updated_ts{};
    int line_count{};
    std::string status_code{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string effective_date{};
    std::string created_by{};
};

/// MarineBordereauRater validates marine bordereau once the treaty year rolls over.
class MarineBordereauRater {
public:
    explicit MarineBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineBordereauInput& in) const;
    double rateSurcharge(const MarineBordereauInput& in) const;
    double rateDiscountByRoute(const MarineBordereauInput& in) const;
    double rateBrokerage(const MarineBordereauInput& in) const;
    double rateReserveByClass(const MarineBordereauInput& in) const;
    double rateReserveByRoute(const MarineBordereauInput& in) const;
    double rateDiscountByClass(const MarineBordereauInput& in) const;
    double rateLevy(const MarineBordereauInput& in) const;
    double rateDiscount(const MarineBordereauInput& in) const;
    double rateExcessByRoute(const MarineBordereauInput& in) const;
    double rateDiscountForTerm(const MarineBordereauInput& in) const;
    std::vector<std::string> validate(const MarineBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
