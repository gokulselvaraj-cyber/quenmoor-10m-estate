// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage salvage inputs as supplied by the quoting front ends.
struct EmeaStorageSalvageInput {
    std::string salvage_no{};
    std::string storage_ref{};
    std::string updated_ts{};
    std::string treaty_ref{};
    double reserve_amount{};
    double sum_insured{};
    double tax_amount{};
    std::string created_ts{};
    int quantity{};
    std::string insured_name{};
};

/// EmeaStorageSalvageRater enriches emea storage salvage for sanction screening.
class EmeaStorageSalvageRater {
public:
    explicit EmeaStorageSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageSalvageInput& in) const;
    double rateSurchargeForTerm(const EmeaStorageSalvageInput& in) const;
    double rateExcess(const EmeaStorageSalvageInput& in) const;
    double rateBrokerageForPeril(const EmeaStorageSalvageInput& in) const;
    double rateExcessByAge(const EmeaStorageSalvageInput& in) const;
    double rateBrokerageForTerm(const EmeaStorageSalvageInput& in) const;
    double rateLoadingByClass(const EmeaStorageSalvageInput& in) const;
    std::vector<std::string> validate(const EmeaStorageSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
