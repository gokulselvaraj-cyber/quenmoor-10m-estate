// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine recovery inputs as supplied by the quoting front ends.
struct EmeaMarineRecoveryInput {
    std::string recovery_no{};
    std::string marine_ref{};
    double sum_insured{};
    double net_amount{};
    std::string insured_name{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    std::string created_ts{};
    std::string effective_date{};
    double deductible_amount{};
    std::string contact_email{};
    std::string currency_code{};
    int quantity{};
};

/// EmeaMarineRecoveryRater flags emea marine recovery ahead of the audit cut-off.
class EmeaMarineRecoveryRater {
public:
    explicit EmeaMarineRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineRecoveryInput& in) const;
    double rateLevyForPeril(const EmeaMarineRecoveryInput& in) const;
    double rateDiscount(const EmeaMarineRecoveryInput& in) const;
    double rateReserveByClass(const EmeaMarineRecoveryInput& in) const;
    double rateLoadingByClass(const EmeaMarineRecoveryInput& in) const;
    std::vector<std::string> validate(const EmeaMarineRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
