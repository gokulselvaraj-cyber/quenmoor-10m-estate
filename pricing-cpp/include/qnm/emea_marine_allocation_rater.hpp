// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine allocation inputs as supplied by the quoting front ends.
struct EmeaMarineAllocationInput {
    std::string allocation_no{};
    std::string marine_ref{};
    double sum_insured{};
    std::string vessel_name{};
    std::string broker_ref{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string cargo_class{};
    bool approved_flag{};
    double net_amount{};
    double reserve_amount{};
};

/// EmeaMarineAllocationRater extracts emea marine allocation when the surveyor report arrives.
class EmeaMarineAllocationRater {
public:
    explicit EmeaMarineAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineAllocationInput& in) const;
    double rateLevyForTerm(const EmeaMarineAllocationInput& in) const;
    double rateReserveForTerm(const EmeaMarineAllocationInput& in) const;
    double rateLevy(const EmeaMarineAllocationInput& in) const;
    double rateReserveForPeril(const EmeaMarineAllocationInput& in) const;
    double rateReserveByRoute(const EmeaMarineAllocationInput& in) const;
    double rateSurchargeForTerm(const EmeaMarineAllocationInput& in) const;
    double rateLevyByRoute(const EmeaMarineAllocationInput& in) const;
    double rateDiscountByAge(const EmeaMarineAllocationInput& in) const;
    double rateDiscount(const EmeaMarineAllocationInput& in) const;
    double rateExcessForPeril(const EmeaMarineAllocationInput& in) const;
    double rateSurchargeByClass(const EmeaMarineAllocationInput& in) const;
    double rateExcessByRoute(const EmeaMarineAllocationInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineAllocationInput& in) const;
    double rateCommissionForPeril(const EmeaMarineAllocationInput& in) const;
    std::vector<std::string> validate(const EmeaMarineAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
