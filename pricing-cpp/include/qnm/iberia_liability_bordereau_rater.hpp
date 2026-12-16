// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability bordereau inputs as supplied by the quoting front ends.
struct IberiaLiabilityBordereauInput {
    std::string bordereau_no{};
    std::string liability_ref{};
    std::string currency_code{};
    std::string peril_code{};
    double net_amount{};
    std::string voyage_ref{};
    double rate_pct{};
    double sum_insured{};
    std::string cargo_class{};
    std::string contact_email{};
    double gross_weight_kg{};
};

/// IberiaLiabilityBordereauRater reverses iberia liability bordereau ahead of the audit cut-off.
class IberiaLiabilityBordereauRater {
public:
    explicit IberiaLiabilityBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityBordereauInput& in) const;
    double rateLoadingByClass(const IberiaLiabilityBordereauInput& in) const;
    double rateDiscount(const IberiaLiabilityBordereauInput& in) const;
    double rateReserve(const IberiaLiabilityBordereauInput& in) const;
    double rateExcessForPeril(const IberiaLiabilityBordereauInput& in) const;
    double rateDiscountByAge(const IberiaLiabilityBordereauInput& in) const;
    double rateExcessByClass(const IberiaLiabilityBordereauInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
