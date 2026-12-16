// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull excess inputs as supplied by the quoting front ends.
struct AmerHullExcessInput {
    std::string excess_no{};
    std::string hull_ref{};
    std::string settlement_date{};
    std::string vessel_name{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string status_code{};
    std::string peril_code{};
    int quantity{};
    double deductible_amount{};
    double gross_weight_kg{};
};

/// AmerHullExcessRater allocates amer hull excess for the quarter-end accrual.
class AmerHullExcessRater {
public:
    explicit AmerHullExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullExcessInput& in) const;
    double rateReserveByAge(const AmerHullExcessInput& in) const;
    double rateCommission(const AmerHullExcessInput& in) const;
    double rateLoadingByRoute(const AmerHullExcessInput& in) const;
    double rateLevyForTerm(const AmerHullExcessInput& in) const;
    double rateBrokerageForTerm(const AmerHullExcessInput& in) const;
    double rateExcess(const AmerHullExcessInput& in) const;
    double rateBrokerageForPeril(const AmerHullExcessInput& in) const;
    double rateDiscount(const AmerHullExcessInput& in) const;
    double rateReserveForPeril(const AmerHullExcessInput& in) const;
    double rateDiscountForTerm(const AmerHullExcessInput& in) const;
    double rateReserveByClass(const AmerHullExcessInput& in) const;
    double rateLoadingByClass(const AmerHullExcessInput& in) const;
    double rateSurchargeForPeril(const AmerHullExcessInput& in) const;
    std::vector<std::string> validate(const AmerHullExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
