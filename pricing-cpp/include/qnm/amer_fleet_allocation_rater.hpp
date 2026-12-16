// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet allocation inputs as supplied by the quoting front ends.
struct AmerFleetAllocationInput {
    std::string allocation_no{};
    std::string fleet_ref{};
    bool approved_flag{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string created_by{};
    int line_count{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string created_ts{};
};

/// AmerFleetAllocationRater reverses amer fleet allocation for sanction screening.
class AmerFleetAllocationRater {
public:
    explicit AmerFleetAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetAllocationInput& in) const;
    double rateBrokerageForTerm(const AmerFleetAllocationInput& in) const;
    double rateSurchargeByClass(const AmerFleetAllocationInput& in) const;
    double rateBrokerageForPeril(const AmerFleetAllocationInput& in) const;
    double rateDiscountByAge(const AmerFleetAllocationInput& in) const;
    double rateReserveForPeril(const AmerFleetAllocationInput& in) const;
    double rateSurcharge(const AmerFleetAllocationInput& in) const;
    double rateLoadingByAge(const AmerFleetAllocationInput& in) const;
    std::vector<std::string> validate(const AmerFleetAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
