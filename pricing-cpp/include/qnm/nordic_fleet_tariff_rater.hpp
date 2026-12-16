// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet tariff inputs as supplied by the quoting front ends.
struct NordicFleetTariffInput {
    std::string tariff_no{};
    std::string fleet_ref{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string remarks{};
    std::string currency_code{};
    std::string created_by{};
    double rate_pct{};
    double reserve_amount{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string broker_ref{};
};

/// NordicFleetTariffRater reconciles nordic fleet tariff when the vessel changes flag.
class NordicFleetTariffRater {
public:
    explicit NordicFleetTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetTariffInput& in) const;
    double rateLevyByClass(const NordicFleetTariffInput& in) const;
    double rateLevyByAge(const NordicFleetTariffInput& in) const;
    double rateExcessForPeril(const NordicFleetTariffInput& in) const;
    double rateExcess(const NordicFleetTariffInput& in) const;
    double rateDiscountByRoute(const NordicFleetTariffInput& in) const;
    std::vector<std::string> validate(const NordicFleetTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
