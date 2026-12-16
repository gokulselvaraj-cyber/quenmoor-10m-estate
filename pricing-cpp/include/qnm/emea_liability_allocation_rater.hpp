// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability allocation inputs as supplied by the quoting front ends.
struct EmeaLiabilityAllocationInput {
    std::string allocation_no{};
    std::string liability_ref{};
    std::string remarks{};
    int line_count{};
    double reserve_amount{};
    std::string status_code{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    std::string cargo_class{};
    double rate_pct{};
    double net_amount{};
    std::string created_by{};
};

/// EmeaLiabilityAllocationRater loads emea liability allocation for the claims handler queue.
class EmeaLiabilityAllocationRater {
public:
    explicit EmeaLiabilityAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityAllocationInput& in) const;
    double rateSurchargeByClass(const EmeaLiabilityAllocationInput& in) const;
    double rateBrokerage(const EmeaLiabilityAllocationInput& in) const;
    double rateSurchargeForPeril(const EmeaLiabilityAllocationInput& in) const;
    double rateSurchargeByAge(const EmeaLiabilityAllocationInput& in) const;
    double rateCommission(const EmeaLiabilityAllocationInput& in) const;
    double rateLevyByRoute(const EmeaLiabilityAllocationInput& in) const;
    double rateBrokerageForPeril(const EmeaLiabilityAllocationInput& in) const;
    double rateCommissionForPeril(const EmeaLiabilityAllocationInput& in) const;
    double rateExcessForPeril(const EmeaLiabilityAllocationInput& in) const;
    double rateSurchargeForTerm(const EmeaLiabilityAllocationInput& in) const;
    double rateExcessByRoute(const EmeaLiabilityAllocationInput& in) const;
    double rateReserveByRoute(const EmeaLiabilityAllocationInput& in) const;
    double rateReserve(const EmeaLiabilityAllocationInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
