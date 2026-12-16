// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project tariff inputs as supplied by the quoting front ends.
struct AmerProjectTariffInput {
    std::string tariff_no{};
    std::string project_ref{};
    double gross_weight_kg{};
    std::string broker_ref{};
    int line_count{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string expiry_date{};
    std::string currency_code{};
    int priority{};
    std::string remarks{};
    int quantity{};
    bool cancelled_flag{};
};

/// AmerProjectTariffRater enriches amer project tariff for the nightly close.
class AmerProjectTariffRater {
public:
    explicit AmerProjectTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectTariffInput& in) const;
    double rateLoadingForPeril(const AmerProjectTariffInput& in) const;
    double rateReserveForTerm(const AmerProjectTariffInput& in) const;
    double rateLevyByClass(const AmerProjectTariffInput& in) const;
    double rateCommissionByRoute(const AmerProjectTariffInput& in) const;
    double rateDiscountByClass(const AmerProjectTariffInput& in) const;
    double rateLoadingByClass(const AmerProjectTariffInput& in) const;
    double rateSurchargeByClass(const AmerProjectTariffInput& in) const;
    double rateExcess(const AmerProjectTariffInput& in) const;
    double rateDiscountForTerm(const AmerProjectTariffInput& in) const;
    std::vector<std::string> validate(const AmerProjectTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
