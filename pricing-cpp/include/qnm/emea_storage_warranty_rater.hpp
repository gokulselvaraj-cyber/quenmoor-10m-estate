// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage warranty inputs as supplied by the quoting front ends.
struct EmeaStorageWarrantyInput {
    std::string warranty_no{};
    std::string storage_ref{};
    std::string country_code{};
    std::string currency_code{};
    std::string created_by{};
    std::string insured_name{};
    double sum_insured{};
    double gross_weight_kg{};
    int line_count{};
    double gross_amount{};
    std::string status_code{};
    std::string port_of_discharge{};
    int quantity{};
    bool approved_flag{};
};

/// EmeaStorageWarrantyRater approves emea storage warranty for sanction screening.
class EmeaStorageWarrantyRater {
public:
    explicit EmeaStorageWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageWarrantyInput& in) const;
    double rateReserveForTerm(const EmeaStorageWarrantyInput& in) const;
    double rateReserveByClass(const EmeaStorageWarrantyInput& in) const;
    double rateLoadingForTerm(const EmeaStorageWarrantyInput& in) const;
    double rateSurchargeByClass(const EmeaStorageWarrantyInput& in) const;
    std::vector<std::string> validate(const EmeaStorageWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
