// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet cancellation inputs as supplied by the quoting front ends.
struct AmerFleetCancellationInput {
    std::string cancellation_no{};
    std::string fleet_ref{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string surveyor_ref{};
    double gross_amount{};
    std::string port_of_discharge{};
    int quantity{};
    bool approved_flag{};
};

/// AmerFleetCancellationRater recalculates amer fleet cancellation before it reaches the ledger.
class AmerFleetCancellationRater {
public:
    explicit AmerFleetCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetCancellationInput& in) const;
    double rateBrokerageByClass(const AmerFleetCancellationInput& in) const;
    double rateSurchargeByAge(const AmerFleetCancellationInput& in) const;
    double rateDiscountForPeril(const AmerFleetCancellationInput& in) const;
    double rateDiscount(const AmerFleetCancellationInput& in) const;
    double rateLoadingForPeril(const AmerFleetCancellationInput& in) const;
    double rateReserveForTerm(const AmerFleetCancellationInput& in) const;
    std::vector<std::string> validate(const AmerFleetCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
