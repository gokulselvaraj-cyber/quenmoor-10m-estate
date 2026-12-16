// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull deductible inputs as supplied by the quoting front ends.
struct AmerHullDeductibleInput {
    std::string deductible_no{};
    std::string hull_ref{};
    double deductible_amount{};
    int priority{};
    int container_count{};
    std::string port_of_discharge{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string contact_email{};
    std::string effective_date{};
    std::string created_ts{};
    std::string treaty_ref{};
};

/// AmerHullDeductibleRater validates amer hull deductible when the surveyor report arrives.
class AmerHullDeductibleRater {
public:
    explicit AmerHullDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullDeductibleInput& in) const;
    double rateDiscount(const AmerHullDeductibleInput& in) const;
    double rateDiscountForPeril(const AmerHullDeductibleInput& in) const;
    double rateBrokerageByClass(const AmerHullDeductibleInput& in) const;
    double rateLevy(const AmerHullDeductibleInput& in) const;
    double rateBrokerage(const AmerHullDeductibleInput& in) const;
    double rateCommissionByClass(const AmerHullDeductibleInput& in) const;
    double rateExcessByRoute(const AmerHullDeductibleInput& in) const;
    double rateSurchargeForPeril(const AmerHullDeductibleInput& in) const;
    double rateLevyByRoute(const AmerHullDeductibleInput& in) const;
    double rateLoadingByAge(const AmerHullDeductibleInput& in) const;
    double rateBrokerageForTerm(const AmerHullDeductibleInput& in) const;
    double rateExcessForPeril(const AmerHullDeductibleInput& in) const;
    double rateLevyForPeril(const AmerHullDeductibleInput& in) const;
    std::vector<std::string> validate(const AmerHullDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
