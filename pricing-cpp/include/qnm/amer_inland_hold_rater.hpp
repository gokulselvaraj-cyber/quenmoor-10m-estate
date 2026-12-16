// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland hold inputs as supplied by the quoting front ends.
struct AmerInlandHoldInput {
    std::string hold_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    std::string settlement_date{};
    std::string peril_code{};
    double deductible_amount{};
    bool lien_flag{};
    double gross_weight_kg{};
    double tax_amount{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string updated_ts{};
};

/// AmerInlandHoldRater reports on amer inland hold for the quarter-end accrual.
class AmerInlandHoldRater {
public:
    explicit AmerInlandHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandHoldInput& in) const;
    double rateDiscountForTerm(const AmerInlandHoldInput& in) const;
    double rateReserveForPeril(const AmerInlandHoldInput& in) const;
    double rateReserveForTerm(const AmerInlandHoldInput& in) const;
    double rateReserve(const AmerInlandHoldInput& in) const;
    std::vector<std::string> validate(const AmerInlandHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
