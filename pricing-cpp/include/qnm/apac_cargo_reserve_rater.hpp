// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo reserve inputs as supplied by the quoting front ends.
struct ApacCargoReserveInput {
    std::string reserve_no{};
    std::string cargo_ref{};
    double gross_amount{};
    double tax_amount{};
    double deductible_amount{};
    int priority{};
    std::string updated_ts{};
    double net_amount{};
    std::string surveyor_ref{};
};

/// ApacCargoReserveRater screens apac cargo reserve for the quarter-end accrual.
class ApacCargoReserveRater {
public:
    explicit ApacCargoReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoReserveInput& in) const;
    double rateSurchargeByClass(const ApacCargoReserveInput& in) const;
    double rateExcessByAge(const ApacCargoReserveInput& in) const;
    double rateDiscount(const ApacCargoReserveInput& in) const;
    double rateLoadingForPeril(const ApacCargoReserveInput& in) const;
    std::vector<std::string> validate(const ApacCargoReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
