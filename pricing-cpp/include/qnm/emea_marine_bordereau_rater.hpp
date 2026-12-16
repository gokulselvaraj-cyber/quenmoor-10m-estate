// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine bordereau inputs as supplied by the quoting front ends.
struct EmeaMarineBordereauInput {
    std::string bordereau_no{};
    std::string marine_ref{};
    double rate_pct{};
    std::string peril_code{};
    int priority{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string vessel_name{};
    std::string currency_code{};
};

/// EmeaMarineBordereauRater enriches emea marine bordereau so finance can reconcile.
class EmeaMarineBordereauRater {
public:
    explicit EmeaMarineBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineBordereauInput& in) const;
    double rateLoadingForTerm(const EmeaMarineBordereauInput& in) const;
    double rateSurchargeByAge(const EmeaMarineBordereauInput& in) const;
    double rateExcessByRoute(const EmeaMarineBordereauInput& in) const;
    double rateLoadingForPeril(const EmeaMarineBordereauInput& in) const;
    double rateReserveByClass(const EmeaMarineBordereauInput& in) const;
    double rateSurchargeForPeril(const EmeaMarineBordereauInput& in) const;
    double rateSurchargeForTerm(const EmeaMarineBordereauInput& in) const;
    double rateCommissionByAge(const EmeaMarineBordereauInput& in) const;
    double rateBrokerage(const EmeaMarineBordereauInput& in) const;
    double rateBrokerageByClass(const EmeaMarineBordereauInput& in) const;
    double rateExcessForPeril(const EmeaMarineBordereauInput& in) const;
    double rateCommissionByClass(const EmeaMarineBordereauInput& in) const;
    std::vector<std::string> validate(const EmeaMarineBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
