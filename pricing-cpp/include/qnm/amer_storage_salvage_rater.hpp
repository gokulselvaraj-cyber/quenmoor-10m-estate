// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage salvage inputs as supplied by the quoting front ends.
struct AmerStorageSalvageInput {
    std::string salvage_no{};
    std::string storage_ref{};
    std::string created_by{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string created_ts{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    bool cancelled_flag{};
};

/// AmerStorageSalvageRater extracts amer storage salvage before it reaches the ledger.
class AmerStorageSalvageRater {
public:
    explicit AmerStorageSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageSalvageInput& in) const;
    double rateExcessForTerm(const AmerStorageSalvageInput& in) const;
    double rateReserveForPeril(const AmerStorageSalvageInput& in) const;
    double rateExcessForPeril(const AmerStorageSalvageInput& in) const;
    double rateExcessByAge(const AmerStorageSalvageInput& in) const;
    double rateCommission(const AmerStorageSalvageInput& in) const;
    double rateBrokerageByClass(const AmerStorageSalvageInput& in) const;
    double rateExcess(const AmerStorageSalvageInput& in) const;
    std::vector<std::string> validate(const AmerStorageSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
