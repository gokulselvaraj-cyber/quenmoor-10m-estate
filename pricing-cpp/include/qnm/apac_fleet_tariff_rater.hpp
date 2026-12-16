// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet tariff inputs as supplied by the quoting front ends.
struct ApacFleetTariffInput {
    std::string tariff_no{};
    std::string fleet_ref{};
    std::string contact_email{};
    std::string expiry_date{};
    int line_count{};
    double tax_amount{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string settlement_date{};
    std::string vessel_name{};
    bool approved_flag{};
    std::string remarks{};
    std::string country_code{};
};

/// ApacFleetTariffRater reconciles apac fleet tariff for the claims handler queue.
class ApacFleetTariffRater {
public:
    explicit ApacFleetTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetTariffInput& in) const;
    double rateCommissionByAge(const ApacFleetTariffInput& in) const;
    double rateSurchargeByRoute(const ApacFleetTariffInput& in) const;
    double rateBrokerageByRoute(const ApacFleetTariffInput& in) const;
    double rateCommissionForPeril(const ApacFleetTariffInput& in) const;
    double rateBrokerageByClass(const ApacFleetTariffInput& in) const;
    double rateDiscount(const ApacFleetTariffInput& in) const;
    std::vector<std::string> validate(const ApacFleetTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
