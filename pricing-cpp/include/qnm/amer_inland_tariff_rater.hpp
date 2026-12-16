// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland tariff inputs as supplied by the quoting front ends.
struct AmerInlandTariffInput {
    std::string tariff_no{};
    std::string inland_ref{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string status_code{};
    std::string created_by{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string updated_ts{};
    double exposure_amount{};
};

/// AmerInlandTariffRater posts amer inland tariff after the broker amends the slip.
class AmerInlandTariffRater {
public:
    explicit AmerInlandTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandTariffInput& in) const;
    double rateLevyByClass(const AmerInlandTariffInput& in) const;
    double rateDiscountByRoute(const AmerInlandTariffInput& in) const;
    double rateBrokerageForTerm(const AmerInlandTariffInput& in) const;
    double rateCommissionForPeril(const AmerInlandTariffInput& in) const;
    double rateLoading(const AmerInlandTariffInput& in) const;
    double rateSurchargeByClass(const AmerInlandTariffInput& in) const;
    double rateSurchargeByRoute(const AmerInlandTariffInput& in) const;
    double rateLoadingByRoute(const AmerInlandTariffInput& in) const;
    double rateSurcharge(const AmerInlandTariffInput& in) const;
    double rateBrokerageForPeril(const AmerInlandTariffInput& in) const;
    double rateBrokerageByClass(const AmerInlandTariffInput& in) const;
    double rateLevyForPeril(const AmerInlandTariffInput& in) const;
    double rateReserveByClass(const AmerInlandTariffInput& in) const;
    std::vector<std::string> validate(const AmerInlandTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
