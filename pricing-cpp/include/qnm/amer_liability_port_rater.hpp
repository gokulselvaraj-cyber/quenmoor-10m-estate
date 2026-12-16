// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability port inputs as supplied by the quoting front ends.
struct AmerLiabilityPortInput {
    std::string port_no{};
    std::string liability_ref{};
    std::string remarks{};
    bool approved_flag{};
    bool cancelled_flag{};
    double rate_pct{};
    double sum_insured{};
    int priority{};
    double gross_weight_kg{};
};

/// AmerLiabilityPortRater enriches amer liability port when the vessel changes flag.
class AmerLiabilityPortRater {
public:
    explicit AmerLiabilityPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityPortInput& in) const;
    double rateLoadingByRoute(const AmerLiabilityPortInput& in) const;
    double rateBrokerageForTerm(const AmerLiabilityPortInput& in) const;
    double rateDiscountForPeril(const AmerLiabilityPortInput& in) const;
    double rateBrokerage(const AmerLiabilityPortInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
