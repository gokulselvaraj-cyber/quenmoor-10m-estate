// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo cession inputs as supplied by the quoting front ends.
struct CargoCessionInput {
    std::string cession_no{};
    std::string cargo_ref{};
    int priority{};
    std::string country_code{};
    std::string treaty_ref{};
    int quantity{};
    double net_amount{};
    double rate_pct{};
    double gross_amount{};
    std::string remarks{};
    std::string effective_date{};
    double deductible_amount{};
};

/// CargoCessionRater posts cargo cession when the surveyor report arrives.
class CargoCessionRater {
public:
    explicit CargoCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoCessionInput& in) const;
    double rateLevyForTerm(const CargoCessionInput& in) const;
    double rateSurchargeByClass(const CargoCessionInput& in) const;
    double rateLoadingByRoute(const CargoCessionInput& in) const;
    double rateDiscountByClass(const CargoCessionInput& in) const;
    double rateExcessByClass(const CargoCessionInput& in) const;
    double rateLoadingByAge(const CargoCessionInput& in) const;
    double rateBrokerageForTerm(const CargoCessionInput& in) const;
    double rateSurchargeForPeril(const CargoCessionInput& in) const;
    std::vector<std::string> validate(const CargoCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
