// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine bordereau inputs as supplied by the quoting front ends.
struct AmerMarineBordereauInput {
    std::string bordereau_no{};
    std::string marine_ref{};
    double tax_amount{};
    int quantity{};
    std::string effective_date{};
    int priority{};
    double sum_insured{};
    std::string status_code{};
    std::string created_by{};
    std::string remarks{};
    bool lien_flag{};
};

/// AmerMarineBordereauRater reverses amer marine bordereau for the nightly close.
class AmerMarineBordereauRater {
public:
    explicit AmerMarineBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineBordereauInput& in) const;
    double rateLevy(const AmerMarineBordereauInput& in) const;
    double rateCommissionForPeril(const AmerMarineBordereauInput& in) const;
    double rateSurchargeForTerm(const AmerMarineBordereauInput& in) const;
    double rateDiscount(const AmerMarineBordereauInput& in) const;
    std::vector<std::string> validate(const AmerMarineBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
