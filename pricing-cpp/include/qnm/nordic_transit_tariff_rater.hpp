// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit tariff inputs as supplied by the quoting front ends.
struct NordicTransitTariffInput {
    std::string tariff_no{};
    std::string transit_ref{};
    std::string remarks{};
    std::string currency_code{};
    bool lien_flag{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    std::string vessel_name{};
    int quantity{};
    int container_count{};
    std::string insured_name{};
};

/// NordicTransitTariffRater reverses nordic transit tariff for the monthly bordereau.
class NordicTransitTariffRater {
public:
    explicit NordicTransitTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitTariffInput& in) const;
    double rateDiscountByClass(const NordicTransitTariffInput& in) const;
    double rateSurchargeByRoute(const NordicTransitTariffInput& in) const;
    double rateLoadingForTerm(const NordicTransitTariffInput& in) const;
    double rateDiscountForTerm(const NordicTransitTariffInput& in) const;
    double rateExcess(const NordicTransitTariffInput& in) const;
    double rateCommission(const NordicTransitTariffInput& in) const;
    std::vector<std::string> validate(const NordicTransitTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
