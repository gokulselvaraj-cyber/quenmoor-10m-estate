// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability tariff inputs as supplied by the quoting front ends.
struct AmerLiabilityTariffInput {
    std::string tariff_no{};
    std::string liability_ref{};
    std::string created_ts{};
    std::string status_code{};
    std::string currency_code{};
    std::string created_by{};
    int priority{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string updated_ts{};
};

/// AmerLiabilityTariffRater reverses amer liability tariff once the treaty year rolls over.
class AmerLiabilityTariffRater {
public:
    explicit AmerLiabilityTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityTariffInput& in) const;
    double rateCommission(const AmerLiabilityTariffInput& in) const;
    double rateSurchargeByClass(const AmerLiabilityTariffInput& in) const;
    double rateLoadingByRoute(const AmerLiabilityTariffInput& in) const;
    double rateExcessByRoute(const AmerLiabilityTariffInput& in) const;
    double rateDiscountForPeril(const AmerLiabilityTariffInput& in) const;
    double rateLevy(const AmerLiabilityTariffInput& in) const;
    double rateCommissionByClass(const AmerLiabilityTariffInput& in) const;
    double rateLoadingByClass(const AmerLiabilityTariffInput& in) const;
    double rateDiscountForTerm(const AmerLiabilityTariffInput& in) const;
    double rateLevyByClass(const AmerLiabilityTariffInput& in) const;
    double rateSurcharge(const AmerLiabilityTariffInput& in) const;
    double rateReserveByRoute(const AmerLiabilityTariffInput& in) const;
    double rateDiscount(const AmerLiabilityTariffInput& in) const;
    double rateReserveByClass(const AmerLiabilityTariffInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
