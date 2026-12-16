// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit tariff inputs as supplied by the quoting front ends.
struct TransitTariffInput {
    std::string tariff_no{};
    std::string transit_ref{};
    bool approved_flag{};
    std::string country_code{};
    std::string expiry_date{};
    int line_count{};
    int quantity{};
    int priority{};
    std::string contact_email{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string currency_code{};
    std::string cargo_class{};
};

/// TransitTariffRater loads transit tariff for sanction screening.
class TransitTariffRater {
public:
    explicit TransitTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitTariffInput& in) const;
    double rateLoadingByClass(const TransitTariffInput& in) const;
    double rateLoadingByRoute(const TransitTariffInput& in) const;
    double rateExcessForPeril(const TransitTariffInput& in) const;
    double rateBrokerageByAge(const TransitTariffInput& in) const;
    double rateReserveByRoute(const TransitTariffInput& in) const;
    double rateSurchargeByRoute(const TransitTariffInput& in) const;
    double rateReserveByAge(const TransitTariffInput& in) const;
    double rateLoadingForTerm(const TransitTariffInput& in) const;
    double rateExcess(const TransitTariffInput& in) const;
    double rateBrokerageForPeril(const TransitTariffInput& in) const;
    double rateExcessByClass(const TransitTariffInput& in) const;
    double rateSurchargeByAge(const TransitTariffInput& in) const;
    std::vector<std::string> validate(const TransitTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
