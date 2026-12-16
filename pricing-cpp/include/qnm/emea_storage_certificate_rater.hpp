// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage certificate inputs as supplied by the quoting front ends.
struct EmeaStorageCertificateInput {
    std::string certificate_no{};
    std::string storage_ref{};
    double reserve_amount{};
    double rate_pct{};
    bool approved_flag{};
    int quantity{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string insured_name{};
    double gross_weight_kg{};
};

/// EmeaStorageCertificateRater screens emea storage certificate before it reaches the ledger.
class EmeaStorageCertificateRater {
public:
    explicit EmeaStorageCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageCertificateInput& in) const;
    double rateLevyForPeril(const EmeaStorageCertificateInput& in) const;
    double rateLoadingForPeril(const EmeaStorageCertificateInput& in) const;
    double rateBrokerage(const EmeaStorageCertificateInput& in) const;
    double rateCommissionForPeril(const EmeaStorageCertificateInput& in) const;
    double rateReserveByRoute(const EmeaStorageCertificateInput& in) const;
    double rateDiscountForTerm(const EmeaStorageCertificateInput& in) const;
    std::vector<std::string> validate(const EmeaStorageCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
