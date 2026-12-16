// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance bordereau inputs as supplied by the quoting front ends.
struct EmeaReinsuranceBordereauInput {
    std::string bordereau_no{};
    std::string reinsurance_ref{};
    double rate_pct{};
    std::string settlement_date{};
    std::string updated_ts{};
    double gross_weight_kg{};
    int quantity{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    std::string remarks{};
};

/// EmeaReinsuranceBordereauRater re-rates emea reinsurance bordereau for the claims handler queue.
class EmeaReinsuranceBordereauRater {
public:
    explicit EmeaReinsuranceBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceBordereauInput& in) const;
    double rateSurchargeForTerm(const EmeaReinsuranceBordereauInput& in) const;
    double rateCommissionByClass(const EmeaReinsuranceBordereauInput& in) const;
    double rateExcessByClass(const EmeaReinsuranceBordereauInput& in) const;
    double rateReserveByRoute(const EmeaReinsuranceBordereauInput& in) const;
    double rateCommissionByAge(const EmeaReinsuranceBordereauInput& in) const;
    double rateCommissionForTerm(const EmeaReinsuranceBordereauInput& in) const;
    double rateLevyByClass(const EmeaReinsuranceBordereauInput& in) const;
    double rateCommissionForPeril(const EmeaReinsuranceBordereauInput& in) const;
    double rateLoading(const EmeaReinsuranceBordereauInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
