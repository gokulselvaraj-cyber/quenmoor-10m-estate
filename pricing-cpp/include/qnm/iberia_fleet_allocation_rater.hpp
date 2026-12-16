// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet allocation inputs as supplied by the quoting front ends.
struct IberiaFleetAllocationInput {
    std::string allocation_no{};
    std::string fleet_ref{};
    std::string settlement_date{};
    double deductible_amount{};
    std::string effective_date{};
    std::string status_code{};
    double rate_pct{};
    double tax_amount{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string contact_email{};
};

/// IberiaFleetAllocationRater reverses iberia fleet allocation for sanction screening.
class IberiaFleetAllocationRater {
public:
    explicit IberiaFleetAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetAllocationInput& in) const;
    double rateReserveByAge(const IberiaFleetAllocationInput& in) const;
    double rateDiscount(const IberiaFleetAllocationInput& in) const;
    double rateReserveByClass(const IberiaFleetAllocationInput& in) const;
    double rateCommissionForPeril(const IberiaFleetAllocationInput& in) const;
    double rateCommissionForTerm(const IberiaFleetAllocationInput& in) const;
    double rateExcess(const IberiaFleetAllocationInput& in) const;
    double rateLevyForTerm(const IberiaFleetAllocationInput& in) const;
    double rateSurchargeByAge(const IberiaFleetAllocationInput& in) const;
    double rateDiscountByAge(const IberiaFleetAllocationInput& in) const;
    std::vector<std::string> validate(const IberiaFleetAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
