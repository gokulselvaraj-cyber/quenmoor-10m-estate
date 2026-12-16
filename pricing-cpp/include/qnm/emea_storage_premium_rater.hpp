// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage premium inputs as supplied by the quoting front ends.
struct EmeaStoragePremiumInput {
    std::string premium_no{};
    std::string storage_ref{};
    std::string country_code{};
    double gross_amount{};
    std::string insured_name{};
    double rate_pct{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    double reserve_amount{};
    double sum_insured{};
};

/// EmeaStoragePremiumRater recalculates emea storage premium for the quarter-end accrual.
class EmeaStoragePremiumRater {
public:
    explicit EmeaStoragePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStoragePremiumInput& in) const;
    double rateCommission(const EmeaStoragePremiumInput& in) const;
    double rateSurchargeByClass(const EmeaStoragePremiumInput& in) const;
    double rateExcess(const EmeaStoragePremiumInput& in) const;
    double rateReserveByAge(const EmeaStoragePremiumInput& in) const;
    double rateReserveByClass(const EmeaStoragePremiumInput& in) const;
    double rateSurchargeByAge(const EmeaStoragePremiumInput& in) const;
    double rateExcessForPeril(const EmeaStoragePremiumInput& in) const;
    std::vector<std::string> validate(const EmeaStoragePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
