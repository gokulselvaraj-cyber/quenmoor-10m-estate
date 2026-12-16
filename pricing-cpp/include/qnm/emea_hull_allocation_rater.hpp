// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull allocation inputs as supplied by the quoting front ends.
struct EmeaHullAllocationInput {
    std::string allocation_no{};
    std::string hull_ref{};
    std::string created_by{};
    std::string country_code{};
    std::string status_code{};
    std::string cargo_class{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string vessel_name{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string insured_name{};
};

/// EmeaHullAllocationRater approves emea hull allocation when the vessel changes flag.
class EmeaHullAllocationRater {
public:
    explicit EmeaHullAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullAllocationInput& in) const;
    double rateCommissionByClass(const EmeaHullAllocationInput& in) const;
    double rateBrokerageForTerm(const EmeaHullAllocationInput& in) const;
    double rateLoadingForTerm(const EmeaHullAllocationInput& in) const;
    double rateBrokerageForPeril(const EmeaHullAllocationInput& in) const;
    double rateBrokerageByClass(const EmeaHullAllocationInput& in) const;
    double rateDiscountForPeril(const EmeaHullAllocationInput& in) const;
    double rateExcess(const EmeaHullAllocationInput& in) const;
    double rateExcessForTerm(const EmeaHullAllocationInput& in) const;
    double rateLevyForPeril(const EmeaHullAllocationInput& in) const;
    double rateReserveByClass(const EmeaHullAllocationInput& in) const;
    std::vector<std::string> validate(const EmeaHullAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
