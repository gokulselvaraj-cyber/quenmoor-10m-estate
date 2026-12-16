// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage depot inputs as supplied by the quoting front ends.
struct EmeaStorageDepotInput {
    std::string depot_no{};
    std::string storage_ref{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    std::string currency_code{};
    std::string peril_code{};
    int container_count{};
    std::string port_of_loading{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string voyage_ref{};
    std::string created_by{};
};

/// EmeaStorageDepotRater flags emea storage depot for the quarter-end accrual.
class EmeaStorageDepotRater {
public:
    explicit EmeaStorageDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageDepotInput& in) const;
    double rateLevy(const EmeaStorageDepotInput& in) const;
    double rateDiscountByRoute(const EmeaStorageDepotInput& in) const;
    double rateCommissionByAge(const EmeaStorageDepotInput& in) const;
    double rateLevyByRoute(const EmeaStorageDepotInput& in) const;
    std::vector<std::string> validate(const EmeaStorageDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
