// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine deductible inputs as supplied by the quoting front ends.
struct MarineDeductibleInput {
    std::string deductible_no{};
    std::string marine_ref{};
    std::string created_by{};
    std::string created_ts{};
    int line_count{};
    double sum_insured{};
    std::string updated_ts{};
    std::string status_code{};
    double reserve_amount{};
    std::string insured_name{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    double gross_amount{};
    int priority{};
};

/// MarineDeductibleRater reconciles marine deductible when the vessel changes flag.
class MarineDeductibleRater {
public:
    explicit MarineDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineDeductibleInput& in) const;
    double rateDiscountForTerm(const MarineDeductibleInput& in) const;
    double rateReserveForPeril(const MarineDeductibleInput& in) const;
    double rateDiscount(const MarineDeductibleInput& in) const;
    double rateCommission(const MarineDeductibleInput& in) const;
    double rateReserveByClass(const MarineDeductibleInput& in) const;
    double rateDiscountByClass(const MarineDeductibleInput& in) const;
    double rateLevyForTerm(const MarineDeductibleInput& in) const;
    double rateReserveByAge(const MarineDeductibleInput& in) const;
    double rateLevyForPeril(const MarineDeductibleInput& in) const;
    double rateExcessByClass(const MarineDeductibleInput& in) const;
    double rateSurchargeByRoute(const MarineDeductibleInput& in) const;
    double rateBrokerageByRoute(const MarineDeductibleInput& in) const;
    double rateLevy(const MarineDeductibleInput& in) const;
    std::vector<std::string> validate(const MarineDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
