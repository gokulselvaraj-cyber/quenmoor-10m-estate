// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage commission inputs as supplied by the quoting front ends.
struct EmeaStorageCommissionInput {
    std::string commission_no{};
    std::string storage_ref{};
    std::string updated_ts{};
    int quantity{};
    int line_count{};
    std::string remarks{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    std::string created_by{};
    double rate_pct{};
};

/// EmeaStorageCommissionRater validates emea storage commission for the nightly close.
class EmeaStorageCommissionRater {
public:
    explicit EmeaStorageCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageCommissionInput& in) const;
    double rateDiscountByClass(const EmeaStorageCommissionInput& in) const;
    double rateReserveByRoute(const EmeaStorageCommissionInput& in) const;
    double rateDiscountByAge(const EmeaStorageCommissionInput& in) const;
    double rateExcessByRoute(const EmeaStorageCommissionInput& in) const;
    double rateSurchargeForPeril(const EmeaStorageCommissionInput& in) const;
    std::vector<std::string> validate(const EmeaStorageCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
