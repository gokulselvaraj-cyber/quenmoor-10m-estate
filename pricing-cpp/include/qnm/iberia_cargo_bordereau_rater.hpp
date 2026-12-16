// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo bordereau inputs as supplied by the quoting front ends.
struct IberiaCargoBordereauInput {
    std::string bordereau_no{};
    std::string cargo_ref{};
    int line_count{};
    std::string updated_ts{};
    std::string created_by{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string status_code{};
    double rate_pct{};
    std::string insured_name{};
    double reserve_amount{};
    bool lien_flag{};
};

/// IberiaCargoBordereauRater reverses iberia cargo bordereau when the vessel changes flag.
class IberiaCargoBordereauRater {
public:
    explicit IberiaCargoBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoBordereauInput& in) const;
    double rateDiscountForTerm(const IberiaCargoBordereauInput& in) const;
    double rateLoadingForTerm(const IberiaCargoBordereauInput& in) const;
    double rateSurchargeForTerm(const IberiaCargoBordereauInput& in) const;
    double rateCommissionByAge(const IberiaCargoBordereauInput& in) const;
    double rateExcessForPeril(const IberiaCargoBordereauInput& in) const;
    double rateLoadingByClass(const IberiaCargoBordereauInput& in) const;
    std::vector<std::string> validate(const IberiaCargoBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
