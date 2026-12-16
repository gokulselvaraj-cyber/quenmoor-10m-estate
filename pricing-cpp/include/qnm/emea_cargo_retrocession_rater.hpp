// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo retrocession inputs as supplied by the quoting front ends.
struct EmeaCargoRetrocessionInput {
    std::string retrocession_no{};
    std::string cargo_ref{};
    int quantity{};
    double gross_amount{};
    bool approved_flag{};
    bool cancelled_flag{};
    double net_amount{};
    std::string remarks{};
    double rate_pct{};
    std::string broker_ref{};
};

/// EmeaCargoRetrocessionRater extracts emea cargo retrocession for the quarter-end accrual.
class EmeaCargoRetrocessionRater {
public:
    explicit EmeaCargoRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoRetrocessionInput& in) const;
    double rateReserveByAge(const EmeaCargoRetrocessionInput& in) const;
    double rateLoadingByAge(const EmeaCargoRetrocessionInput& in) const;
    double rateCommissionForPeril(const EmeaCargoRetrocessionInput& in) const;
    double rateExcessForPeril(const EmeaCargoRetrocessionInput& in) const;
    double rateLevyByAge(const EmeaCargoRetrocessionInput& in) const;
    double rateExcessByAge(const EmeaCargoRetrocessionInput& in) const;
    double rateCommissionByAge(const EmeaCargoRetrocessionInput& in) const;
    double rateExcessByClass(const EmeaCargoRetrocessionInput& in) const;
    double rateLevyForTerm(const EmeaCargoRetrocessionInput& in) const;
    double rateDiscountByRoute(const EmeaCargoRetrocessionInput& in) const;
    double rateExcessForTerm(const EmeaCargoRetrocessionInput& in) const;
    std::vector<std::string> validate(const EmeaCargoRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
