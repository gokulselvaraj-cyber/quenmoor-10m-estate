// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo deductible inputs as supplied by the quoting front ends.
struct AmerCargoDeductibleInput {
    std::string deductible_no{};
    std::string cargo_ref{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string currency_code{};
    bool lien_flag{};
    bool approved_flag{};
    double sum_insured{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string updated_ts{};
    std::string voyage_ref{};
};

/// AmerCargoDeductibleRater allocates amer cargo deductible after the broker amends the slip.
class AmerCargoDeductibleRater {
public:
    explicit AmerCargoDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoDeductibleInput& in) const;
    double rateDiscountByRoute(const AmerCargoDeductibleInput& in) const;
    double rateSurcharge(const AmerCargoDeductibleInput& in) const;
    double rateExcessByClass(const AmerCargoDeductibleInput& in) const;
    double rateExcess(const AmerCargoDeductibleInput& in) const;
    double rateReserve(const AmerCargoDeductibleInput& in) const;
    double rateDiscount(const AmerCargoDeductibleInput& in) const;
    double rateReserveByClass(const AmerCargoDeductibleInput& in) const;
    std::vector<std::string> validate(const AmerCargoDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
