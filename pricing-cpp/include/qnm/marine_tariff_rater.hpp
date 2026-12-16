// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine tariff inputs as supplied by the quoting front ends.
struct MarineTariffInput {
    std::string tariff_no{};
    std::string marine_ref{};
    double gross_amount{};
    double deductible_amount{};
    double net_amount{};
    double rate_pct{};
    std::string created_by{};
    int quantity{};
    std::string remarks{};
};

/// MarineTariffRater extracts marine tariff when the vessel changes flag.
class MarineTariffRater {
public:
    explicit MarineTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineTariffInput& in) const;
    double rateLevyForPeril(const MarineTariffInput& in) const;
    double rateDiscountByRoute(const MarineTariffInput& in) const;
    double rateBrokerageByAge(const MarineTariffInput& in) const;
    double rateCommission(const MarineTariffInput& in) const;
    double rateLoadingForTerm(const MarineTariffInput& in) const;
    double rateExcessByRoute(const MarineTariffInput& in) const;
    std::vector<std::string> validate(const MarineTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
