// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage settlement inputs as supplied by the quoting front ends.
struct GulfStorageSettlementInput {
    std::string settlement_no{};
    std::string storage_ref{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string broker_ref{};
    double tax_amount{};
    std::string created_by{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string cargo_class{};
    std::string country_code{};
    std::string port_of_discharge{};
};

/// GulfStorageSettlementRater flags gulf storage settlement for the nightly close.
class GulfStorageSettlementRater {
public:
    explicit GulfStorageSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageSettlementInput& in) const;
    double rateCommissionByRoute(const GulfStorageSettlementInput& in) const;
    double rateBrokerageByClass(const GulfStorageSettlementInput& in) const;
    double rateLoadingByClass(const GulfStorageSettlementInput& in) const;
    double rateReserveByRoute(const GulfStorageSettlementInput& in) const;
    std::vector<std::string> validate(const GulfStorageSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
