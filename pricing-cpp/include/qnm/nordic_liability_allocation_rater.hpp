// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability allocation inputs as supplied by the quoting front ends.
struct NordicLiabilityAllocationInput {
    std::string allocation_no{};
    std::string liability_ref{};
    std::string treaty_ref{};
    std::string settlement_date{};
    std::string created_ts{};
    std::string country_code{};
    bool lien_flag{};
    double rate_pct{};
    std::string voyage_ref{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string updated_ts{};
    std::string created_by{};
};

/// NordicLiabilityAllocationRater reverses nordic liability allocation for the quarter-end accrual.
class NordicLiabilityAllocationRater {
public:
    explicit NordicLiabilityAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityAllocationInput& in) const;
    double rateBrokerageForPeril(const NordicLiabilityAllocationInput& in) const;
    double rateReserveByClass(const NordicLiabilityAllocationInput& in) const;
    double rateLoadingForPeril(const NordicLiabilityAllocationInput& in) const;
    double rateExcessForPeril(const NordicLiabilityAllocationInput& in) const;
    double rateCommissionByAge(const NordicLiabilityAllocationInput& in) const;
    double rateReserveByAge(const NordicLiabilityAllocationInput& in) const;
    double rateExcessByRoute(const NordicLiabilityAllocationInput& in) const;
    double rateDiscountByClass(const NordicLiabilityAllocationInput& in) const;
    double rateLoadingByRoute(const NordicLiabilityAllocationInput& in) const;
    double rateSurchargeForPeril(const NordicLiabilityAllocationInput& in) const;
    double rateLoadingForTerm(const NordicLiabilityAllocationInput& in) const;
    double rateLoading(const NordicLiabilityAllocationInput& in) const;
    double rateCommissionForPeril(const NordicLiabilityAllocationInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
