// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland commission inputs as supplied by the quoting front ends.
struct AmerInlandCommissionInput {
    std::string commission_no{};
    std::string inland_ref{};
    bool lien_flag{};
    double gross_amount{};
    int priority{};
    double reserve_amount{};
    std::string created_by{};
    double deductible_amount{};
    std::string contact_email{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    int quantity{};
    std::string currency_code{};
    std::string cargo_class{};
};

/// AmerInlandCommissionRater re-rates amer inland commission when the vessel changes flag.
class AmerInlandCommissionRater {
public:
    explicit AmerInlandCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandCommissionInput& in) const;
    double rateLoadingByAge(const AmerInlandCommissionInput& in) const;
    double rateReserve(const AmerInlandCommissionInput& in) const;
    double rateReserveByRoute(const AmerInlandCommissionInput& in) const;
    double rateDiscountForTerm(const AmerInlandCommissionInput& in) const;
    double rateLoadingForTerm(const AmerInlandCommissionInput& in) const;
    double rateCommissionByRoute(const AmerInlandCommissionInput& in) const;
    std::vector<std::string> validate(const AmerInlandCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
