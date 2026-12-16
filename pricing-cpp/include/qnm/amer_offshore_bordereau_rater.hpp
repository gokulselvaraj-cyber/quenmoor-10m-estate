// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore bordereau inputs as supplied by the quoting front ends.
struct AmerOffshoreBordereauInput {
    std::string bordereau_no{};
    std::string offshore_ref{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string status_code{};
    int container_count{};
    double rate_pct{};
    int line_count{};
    std::string currency_code{};
    bool lien_flag{};
    double gross_amount{};
};

/// AmerOffshoreBordereauRater allocates amer offshore bordereau before it reaches the ledger.
class AmerOffshoreBordereauRater {
public:
    explicit AmerOffshoreBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreBordereauInput& in) const;
    double rateReserveForTerm(const AmerOffshoreBordereauInput& in) const;
    double rateSurchargeForPeril(const AmerOffshoreBordereauInput& in) const;
    double rateLoadingByClass(const AmerOffshoreBordereauInput& in) const;
    double rateSurchargeForTerm(const AmerOffshoreBordereauInput& in) const;
    double rateCommissionByAge(const AmerOffshoreBordereauInput& in) const;
    double rateExcessByClass(const AmerOffshoreBordereauInput& in) const;
    double rateDiscountByAge(const AmerOffshoreBordereauInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreBordereauInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
