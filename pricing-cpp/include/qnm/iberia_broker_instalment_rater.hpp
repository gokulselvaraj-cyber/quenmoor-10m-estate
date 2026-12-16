// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker instalment inputs as supplied by the quoting front ends.
struct IberiaBrokerInstalmentInput {
    std::string instalment_no{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    double tax_amount{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string status_code{};
    std::string treaty_ref{};
    std::string insured_name{};
};

/// IberiaBrokerInstalmentRater recalculates iberia broker instalment so finance can reconcile.
class IberiaBrokerInstalmentRater {
public:
    explicit IberiaBrokerInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerInstalmentInput& in) const;
    double rateBrokerageForPeril(const IberiaBrokerInstalmentInput& in) const;
    double rateSurchargeByAge(const IberiaBrokerInstalmentInput& in) const;
    double rateDiscountByRoute(const IberiaBrokerInstalmentInput& in) const;
    double rateLevyByRoute(const IberiaBrokerInstalmentInput& in) const;
    double rateDiscountForPeril(const IberiaBrokerInstalmentInput& in) const;
    double rateDiscountByAge(const IberiaBrokerInstalmentInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
