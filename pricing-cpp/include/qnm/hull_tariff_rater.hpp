// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull tariff inputs as supplied by the quoting front ends.
struct HullTariffInput {
    std::string tariff_no{};
    std::string hull_ref{};
    std::string country_code{};
    std::string currency_code{};
    std::string created_ts{};
    int container_count{};
    std::string vessel_name{};
    std::string created_by{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    double reserve_amount{};
    double deductible_amount{};
};

/// HullTariffRater re-rates hull tariff after the broker amends the slip.
class HullTariffRater {
public:
    explicit HullTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullTariffInput& in) const;
    double rateLevy(const HullTariffInput& in) const;
    double rateSurchargeByRoute(const HullTariffInput& in) const;
    double rateExcessByClass(const HullTariffInput& in) const;
    double rateBrokerageForTerm(const HullTariffInput& in) const;
    double rateLevyForPeril(const HullTariffInput& in) const;
    std::vector<std::string> validate(const HullTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
