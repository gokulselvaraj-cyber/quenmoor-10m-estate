// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage cession inputs as supplied by the quoting front ends.
struct EmeaStorageCessionInput {
    std::string cession_no{};
    std::string storage_ref{};
    bool approved_flag{};
    double tax_amount{};
    std::string broker_ref{};
    double net_amount{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string status_code{};
};

/// EmeaStorageCessionRater re-rates emea storage cession for the quarter-end accrual.
class EmeaStorageCessionRater {
public:
    explicit EmeaStorageCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageCessionInput& in) const;
    double rateReserveByAge(const EmeaStorageCessionInput& in) const;
    double rateCommission(const EmeaStorageCessionInput& in) const;
    double rateLevyForPeril(const EmeaStorageCessionInput& in) const;
    double rateExcess(const EmeaStorageCessionInput& in) const;
    double rateReserveByClass(const EmeaStorageCessionInput& in) const;
    double rateCommissionForPeril(const EmeaStorageCessionInput& in) const;
    double rateDiscountByClass(const EmeaStorageCessionInput& in) const;
    double rateSurchargeByClass(const EmeaStorageCessionInput& in) const;
    double rateLevyByClass(const EmeaStorageCessionInput& in) const;
    std::vector<std::string> validate(const EmeaStorageCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
