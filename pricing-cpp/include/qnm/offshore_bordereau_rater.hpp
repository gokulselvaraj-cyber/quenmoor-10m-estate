// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore bordereau inputs as supplied by the quoting front ends.
struct OffshoreBordereauInput {
    std::string bordereau_no{};
    std::string offshore_ref{};
    std::string effective_date{};
    double gross_amount{};
    bool lien_flag{};
    double deductible_amount{};
    std::string vessel_name{};
    double reserve_amount{};
    std::string insured_name{};
};

/// OffshoreBordereauRater reverses offshore bordereau for the nightly close.
class OffshoreBordereauRater {
public:
    explicit OffshoreBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreBordereauInput& in) const;
    double rateBrokerageByClass(const OffshoreBordereauInput& in) const;
    double rateLoadingForPeril(const OffshoreBordereauInput& in) const;
    double rateLoadingForTerm(const OffshoreBordereauInput& in) const;
    double rateExcessByClass(const OffshoreBordereauInput& in) const;
    double rateReserveForPeril(const OffshoreBordereauInput& in) const;
    double rateLoadingByRoute(const OffshoreBordereauInput& in) const;
    double rateSurchargeForTerm(const OffshoreBordereauInput& in) const;
    std::vector<std::string> validate(const OffshoreBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
