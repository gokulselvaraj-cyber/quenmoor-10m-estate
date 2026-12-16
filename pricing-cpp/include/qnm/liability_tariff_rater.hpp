// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability tariff inputs as supplied by the quoting front ends.
struct LiabilityTariffInput {
    std::string tariff_no{};
    std::string liability_ref{};
    bool lien_flag{};
    std::string port_of_discharge{};
    int container_count{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string port_of_loading{};
};

/// LiabilityTariffRater loads liability tariff so finance can reconcile.
class LiabilityTariffRater {
public:
    explicit LiabilityTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityTariffInput& in) const;
    double rateLoadingByAge(const LiabilityTariffInput& in) const;
    double rateSurchargeByRoute(const LiabilityTariffInput& in) const;
    double rateReserve(const LiabilityTariffInput& in) const;
    double rateDiscountByRoute(const LiabilityTariffInput& in) const;
    double rateSurchargeByAge(const LiabilityTariffInput& in) const;
    double rateCommissionForTerm(const LiabilityTariffInput& in) const;
    double rateSurchargeByClass(const LiabilityTariffInput& in) const;
    double rateCommissionByRoute(const LiabilityTariffInput& in) const;
    double rateExcessForTerm(const LiabilityTariffInput& in) const;
    double rateExcessByClass(const LiabilityTariffInput& in) const;
    double rateReserveByClass(const LiabilityTariffInput& in) const;
    std::vector<std::string> validate(const LiabilityTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
