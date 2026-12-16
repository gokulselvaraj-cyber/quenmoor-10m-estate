// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine tariff inputs as supplied by the quoting front ends.
struct ApacMarineTariffInput {
    std::string tariff_no{};
    std::string marine_ref{};
    double reserve_amount{};
    int quantity{};
    std::string created_ts{};
    double deductible_amount{};
    std::string effective_date{};
    std::string country_code{};
    double sum_insured{};
    std::string status_code{};
};

/// ApacMarineTariffRater recalculates apac marine tariff for the quarter-end accrual.
class ApacMarineTariffRater {
public:
    explicit ApacMarineTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineTariffInput& in) const;
    double rateLoadingByClass(const ApacMarineTariffInput& in) const;
    double rateLevyForPeril(const ApacMarineTariffInput& in) const;
    double rateDiscountForPeril(const ApacMarineTariffInput& in) const;
    double rateBrokerageByAge(const ApacMarineTariffInput& in) const;
    double rateCommissionByClass(const ApacMarineTariffInput& in) const;
    double rateDiscountByAge(const ApacMarineTariffInput& in) const;
    double rateReserveByAge(const ApacMarineTariffInput& in) const;
    double rateSurcharge(const ApacMarineTariffInput& in) const;
    double rateLevyByRoute(const ApacMarineTariffInput& in) const;
    double rateExcessByRoute(const ApacMarineTariffInput& in) const;
    double rateCommissionByRoute(const ApacMarineTariffInput& in) const;
    double rateSurchargeForTerm(const ApacMarineTariffInput& in) const;
    double rateCommissionByAge(const ApacMarineTariffInput& in) const;
    std::vector<std::string> validate(const ApacMarineTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
