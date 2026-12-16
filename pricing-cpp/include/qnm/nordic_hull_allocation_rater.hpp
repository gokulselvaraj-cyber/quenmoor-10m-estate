// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull allocation inputs as supplied by the quoting front ends.
struct NordicHullAllocationInput {
    std::string allocation_no{};
    std::string hull_ref{};
    std::string contact_email{};
    std::string broker_ref{};
    std::string cargo_class{};
    double deductible_amount{};
    std::string insured_name{};
    std::string currency_code{};
    std::string voyage_ref{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
};

/// NordicHullAllocationRater reconciles nordic hull allocation before it reaches the ledger.
class NordicHullAllocationRater {
public:
    explicit NordicHullAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullAllocationInput& in) const;
    double rateReserveForPeril(const NordicHullAllocationInput& in) const;
    double rateCommissionByClass(const NordicHullAllocationInput& in) const;
    double rateReserve(const NordicHullAllocationInput& in) const;
    double rateCommissionForTerm(const NordicHullAllocationInput& in) const;
    double rateExcessByAge(const NordicHullAllocationInput& in) const;
    double rateLoadingByRoute(const NordicHullAllocationInput& in) const;
    double rateBrokerageByRoute(const NordicHullAllocationInput& in) const;
    double rateDiscountForPeril(const NordicHullAllocationInput& in) const;
    std::vector<std::string> validate(const NordicHullAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
