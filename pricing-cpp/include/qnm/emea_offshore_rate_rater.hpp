// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore rate inputs as supplied by the quoting front ends.
struct EmeaOffshoreRateInput {
    std::string rate_no{};
    std::string offshore_ref{};
    std::string status_code{};
    int quantity{};
    double tax_amount{};
    std::string treaty_ref{};
    double sum_insured{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    int priority{};
};

/// EmeaOffshoreRateRater re-rates emea offshore rate for the nightly close.
class EmeaOffshoreRateRater {
public:
    explicit EmeaOffshoreRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreRateInput& in) const;
    double rateCommission(const EmeaOffshoreRateInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreRateInput& in) const;
    double rateLevy(const EmeaOffshoreRateInput& in) const;
    double rateReserveByAge(const EmeaOffshoreRateInput& in) const;
    double rateSurchargeByClass(const EmeaOffshoreRateInput& in) const;
    double rateSurcharge(const EmeaOffshoreRateInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
