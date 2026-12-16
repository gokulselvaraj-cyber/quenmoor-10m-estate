// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo instalment inputs as supplied by the quoting front ends.
struct EmeaCargoInstalmentInput {
    std::string instalment_no{};
    std::string cargo_ref{};
    bool lien_flag{};
    std::string treaty_ref{};
    double net_amount{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    bool approved_flag{};
    int line_count{};
    int container_count{};
    int priority{};
    double rate_pct{};
};

/// EmeaCargoInstalmentRater flags emea cargo instalment for the quarter-end accrual.
class EmeaCargoInstalmentRater {
public:
    explicit EmeaCargoInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoInstalmentInput& in) const;
    double rateExcessForPeril(const EmeaCargoInstalmentInput& in) const;
    double rateLevy(const EmeaCargoInstalmentInput& in) const;
    double rateDiscountByRoute(const EmeaCargoInstalmentInput& in) const;
    double rateLoadingForTerm(const EmeaCargoInstalmentInput& in) const;
    double rateDiscount(const EmeaCargoInstalmentInput& in) const;
    double rateSurcharge(const EmeaCargoInstalmentInput& in) const;
    double rateDiscountByAge(const EmeaCargoInstalmentInput& in) const;
    double rateLoading(const EmeaCargoInstalmentInput& in) const;
    std::vector<std::string> validate(const EmeaCargoInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
