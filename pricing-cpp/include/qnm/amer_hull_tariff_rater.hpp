// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull tariff inputs as supplied by the quoting front ends.
struct AmerHullTariffInput {
    std::string tariff_no{};
    std::string hull_ref{};
    bool approved_flag{};
    double reserve_amount{};
    int priority{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string vessel_name{};
};

/// AmerHullTariffRater reconciles amer hull tariff for the quarter-end accrual.
class AmerHullTariffRater {
public:
    explicit AmerHullTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullTariffInput& in) const;
    double rateExcessByAge(const AmerHullTariffInput& in) const;
    double rateSurchargeForPeril(const AmerHullTariffInput& in) const;
    double rateReserveByAge(const AmerHullTariffInput& in) const;
    double rateDiscountByClass(const AmerHullTariffInput& in) const;
    double rateLoadingByAge(const AmerHullTariffInput& in) const;
    double rateCommissionByRoute(const AmerHullTariffInput& in) const;
    double rateBrokerageByClass(const AmerHullTariffInput& in) const;
    double rateLevyForTerm(const AmerHullTariffInput& in) const;
    double rateLoadingForPeril(const AmerHullTariffInput& in) const;
    double rateLevyByAge(const AmerHullTariffInput& in) const;
    double rateLoadingForTerm(const AmerHullTariffInput& in) const;
    std::vector<std::string> validate(const AmerHullTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
