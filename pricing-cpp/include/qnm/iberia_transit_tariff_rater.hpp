// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit tariff inputs as supplied by the quoting front ends.
struct IberiaTransitTariffInput {
    std::string tariff_no{};
    std::string transit_ref{};
    std::string created_ts{};
    int container_count{};
    std::string voyage_ref{};
    int quantity{};
    std::string currency_code{};
    std::string status_code{};
    int priority{};
    std::string remarks{};
    double gross_weight_kg{};
    bool lien_flag{};
    double gross_amount{};
    std::string port_of_discharge{};
};

/// IberiaTransitTariffRater loads iberia transit tariff for sanction screening.
class IberiaTransitTariffRater {
public:
    explicit IberiaTransitTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitTariffInput& in) const;
    double rateReserveForPeril(const IberiaTransitTariffInput& in) const;
    double rateSurchargeForTerm(const IberiaTransitTariffInput& in) const;
    double rateReserveForTerm(const IberiaTransitTariffInput& in) const;
    double rateCommissionByRoute(const IberiaTransitTariffInput& in) const;
    double rateLoadingByAge(const IberiaTransitTariffInput& in) const;
    double rateLevyByClass(const IberiaTransitTariffInput& in) const;
    double rateBrokerageByClass(const IberiaTransitTariffInput& in) const;
    double rateDiscountForTerm(const IberiaTransitTariffInput& in) const;
    double rateLoadingForPeril(const IberiaTransitTariffInput& in) const;
    double rateLoadingByRoute(const IberiaTransitTariffInput& in) const;
    std::vector<std::string> validate(const IberiaTransitTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
