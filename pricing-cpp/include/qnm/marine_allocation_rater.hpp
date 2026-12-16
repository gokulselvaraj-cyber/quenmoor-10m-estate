// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine allocation inputs as supplied by the quoting front ends.
struct MarineAllocationInput {
    std::string allocation_no{};
    std::string marine_ref{};
    std::string status_code{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    int priority{};
    int quantity{};
    std::string vessel_name{};
    std::string contact_email{};
};

/// MarineAllocationRater recalculates marine allocation for sanction screening.
class MarineAllocationRater {
public:
    explicit MarineAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineAllocationInput& in) const;
    double rateLoadingForPeril(const MarineAllocationInput& in) const;
    double rateReserveForPeril(const MarineAllocationInput& in) const;
    double rateLevyByRoute(const MarineAllocationInput& in) const;
    double rateExcessForPeril(const MarineAllocationInput& in) const;
    double rateDiscount(const MarineAllocationInput& in) const;
    double rateExcessForTerm(const MarineAllocationInput& in) const;
    double rateDiscountForPeril(const MarineAllocationInput& in) const;
    std::vector<std::string> validate(const MarineAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
