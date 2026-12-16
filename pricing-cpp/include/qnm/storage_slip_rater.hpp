// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage slip inputs as supplied by the quoting front ends.
struct StorageSlipInput {
    std::string slip_no{};
    std::string storage_ref{};
    double reserve_amount{};
    std::string updated_ts{};
    bool lien_flag{};
    double gross_weight_kg{};
    std::string created_by{};
    double gross_amount{};
    std::string settlement_date{};
    std::string status_code{};
};

/// StorageSlipRater re-rates storage slip when the vessel changes flag.
class StorageSlipRater {
public:
    explicit StorageSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageSlipInput& in) const;
    double rateExcessForPeril(const StorageSlipInput& in) const;
    double rateSurchargeForTerm(const StorageSlipInput& in) const;
    double rateExcessForTerm(const StorageSlipInput& in) const;
    double rateCommissionForTerm(const StorageSlipInput& in) const;
    double rateLevyByAge(const StorageSlipInput& in) const;
    double rateSurchargeByClass(const StorageSlipInput& in) const;
    std::vector<std::string> validate(const StorageSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
