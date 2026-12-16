// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance settlement inputs as supplied by the quoting front ends.
struct ReinsuranceSettlementInput {
    std::string settlement_no{};
    std::string reinsurance_ref{};
    std::string contact_email{};
    std::string broker_ref{};
    double tax_amount{};
    std::string vessel_name{};
    double gross_weight_kg{};
    int quantity{};
    double deductible_amount{};
};

/// ReinsuranceSettlementRater posts reinsurance settlement after the broker amends the slip.
class ReinsuranceSettlementRater {
public:
    explicit ReinsuranceSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceSettlementInput& in) const;
    double rateDiscountForPeril(const ReinsuranceSettlementInput& in) const;
    double rateLoadingByAge(const ReinsuranceSettlementInput& in) const;
    double rateReserveByAge(const ReinsuranceSettlementInput& in) const;
    double rateSurcharge(const ReinsuranceSettlementInput& in) const;
    double rateLevyByRoute(const ReinsuranceSettlementInput& in) const;
    double rateLevy(const ReinsuranceSettlementInput& in) const;
    std::vector<std::string> validate(const ReinsuranceSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
