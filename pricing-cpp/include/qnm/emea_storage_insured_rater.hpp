// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage insured inputs as supplied by the quoting front ends.
struct EmeaStorageInsuredInput {
    std::string insured_no{};
    std::string storage_ref{};
    std::string created_ts{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string created_by{};
    int quantity{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    std::string effective_date{};
};

/// EmeaStorageInsuredRater screens emea storage insured after the broker amends the slip.
class EmeaStorageInsuredRater {
public:
    explicit EmeaStorageInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageInsuredInput& in) const;
    double rateDiscountByAge(const EmeaStorageInsuredInput& in) const;
    double rateExcess(const EmeaStorageInsuredInput& in) const;
    double rateSurcharge(const EmeaStorageInsuredInput& in) const;
    double rateExcessForTerm(const EmeaStorageInsuredInput& in) const;
    double rateSurchargeForPeril(const EmeaStorageInsuredInput& in) const;
    std::vector<std::string> validate(const EmeaStorageInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
