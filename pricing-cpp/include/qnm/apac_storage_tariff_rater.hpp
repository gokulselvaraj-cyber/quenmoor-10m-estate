// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage tariff inputs as supplied by the quoting front ends.
struct ApacStorageTariffInput {
    std::string tariff_no{};
    std::string storage_ref{};
    std::string country_code{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string status_code{};
    double deductible_amount{};
    double reserve_amount{};
    double tax_amount{};
    std::string created_ts{};
    std::string broker_ref{};
};

/// ApacStorageTariffRater reverses apac storage tariff for sanction screening.
class ApacStorageTariffRater {
public:
    explicit ApacStorageTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageTariffInput& in) const;
    double rateCommissionByClass(const ApacStorageTariffInput& in) const;
    double rateDiscountForPeril(const ApacStorageTariffInput& in) const;
    double rateExcessForPeril(const ApacStorageTariffInput& in) const;
    double rateBrokerage(const ApacStorageTariffInput& in) const;
    double rateExcessByClass(const ApacStorageTariffInput& in) const;
    double rateLoadingForPeril(const ApacStorageTariffInput& in) const;
    double rateSurchargeForTerm(const ApacStorageTariffInput& in) const;
    double rateLevyByAge(const ApacStorageTariffInput& in) const;
    double rateBrokerageByClass(const ApacStorageTariffInput& in) const;
    double rateLevyByRoute(const ApacStorageTariffInput& in) const;
    double rateCommissionByRoute(const ApacStorageTariffInput& in) const;
    double rateLoadingByAge(const ApacStorageTariffInput& in) const;
    std::vector<std::string> validate(const ApacStorageTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
