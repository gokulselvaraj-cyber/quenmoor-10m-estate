// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore allocation inputs as supplied by the quoting front ends.
struct EmeaOffshoreAllocationInput {
    std::string allocation_no{};
    std::string offshore_ref{};
    double deductible_amount{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string country_code{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string created_by{};
    int quantity{};
    std::string effective_date{};
};

/// EmeaOffshoreAllocationRater reverses emea offshore allocation for sanction screening.
class EmeaOffshoreAllocationRater {
public:
    explicit EmeaOffshoreAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreAllocationInput& in) const;
    double rateReserve(const EmeaOffshoreAllocationInput& in) const;
    double rateLoadingForPeril(const EmeaOffshoreAllocationInput& in) const;
    double rateSurchargeByRoute(const EmeaOffshoreAllocationInput& in) const;
    double rateExcessForPeril(const EmeaOffshoreAllocationInput& in) const;
    double rateCommissionByAge(const EmeaOffshoreAllocationInput& in) const;
    double rateLevyByAge(const EmeaOffshoreAllocationInput& in) const;
    double rateSurchargeByClass(const EmeaOffshoreAllocationInput& in) const;
    double rateLevy(const EmeaOffshoreAllocationInput& in) const;
    double rateDiscountForPeril(const EmeaOffshoreAllocationInput& in) const;
    double rateLevyForTerm(const EmeaOffshoreAllocationInput& in) const;
    double rateLevyByClass(const EmeaOffshoreAllocationInput& in) const;
    double rateBrokerageForPeril(const EmeaOffshoreAllocationInput& in) const;
    double rateLoadingForTerm(const EmeaOffshoreAllocationInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
