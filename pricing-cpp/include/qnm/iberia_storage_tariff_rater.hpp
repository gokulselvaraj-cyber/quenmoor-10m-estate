// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage tariff inputs as supplied by the quoting front ends.
struct IberiaStorageTariffInput {
    std::string tariff_no{};
    std::string storage_ref{};
    std::string port_of_loading{};
    std::string status_code{};
    double rate_pct{};
    std::string voyage_ref{};
    double reserve_amount{};
    std::string created_by{};
    int quantity{};
};

/// IberiaStorageTariffRater re-rates iberia storage tariff for the monthly bordereau.
class IberiaStorageTariffRater {
public:
    explicit IberiaStorageTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageTariffInput& in) const;
    double rateSurchargeForPeril(const IberiaStorageTariffInput& in) const;
    double rateExcessForPeril(const IberiaStorageTariffInput& in) const;
    double rateBrokerageByRoute(const IberiaStorageTariffInput& in) const;
    double rateLoading(const IberiaStorageTariffInput& in) const;
    double rateLevyForPeril(const IberiaStorageTariffInput& in) const;
    std::vector<std::string> validate(const IberiaStorageTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
