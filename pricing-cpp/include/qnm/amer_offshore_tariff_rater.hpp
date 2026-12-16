// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore tariff inputs as supplied by the quoting front ends.
struct AmerOffshoreTariffInput {
    std::string tariff_no{};
    std::string offshore_ref{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    int container_count{};
    bool approved_flag{};
    double tax_amount{};
    double gross_amount{};
    std::string insured_name{};
    int quantity{};
};

/// AmerOffshoreTariffRater recalculates amer offshore tariff for the claims handler queue.
class AmerOffshoreTariffRater {
public:
    explicit AmerOffshoreTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreTariffInput& in) const;
    double rateBrokerageByRoute(const AmerOffshoreTariffInput& in) const;
    double rateExcess(const AmerOffshoreTariffInput& in) const;
    double rateLoadingByRoute(const AmerOffshoreTariffInput& in) const;
    double rateBrokerageForPeril(const AmerOffshoreTariffInput& in) const;
    double rateLevy(const AmerOffshoreTariffInput& in) const;
    double rateReserveForTerm(const AmerOffshoreTariffInput& in) const;
    double rateDiscountForPeril(const AmerOffshoreTariffInput& in) const;
    double rateCommissionByRoute(const AmerOffshoreTariffInput& in) const;
    double rateCommissionByClass(const AmerOffshoreTariffInput& in) const;
    double rateLoadingByClass(const AmerOffshoreTariffInput& in) const;
    double rateSurchargeForPeril(const AmerOffshoreTariffInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
