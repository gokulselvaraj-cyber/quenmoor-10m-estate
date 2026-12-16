// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet tariff inputs as supplied by the quoting front ends.
struct IberiaFleetTariffInput {
    std::string tariff_no{};
    std::string fleet_ref{};
    int line_count{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string updated_ts{};
    std::string settlement_date{};
    std::string peril_code{};
    std::string status_code{};
};

/// IberiaFleetTariffRater reconciles iberia fleet tariff for the nightly close.
class IberiaFleetTariffRater {
public:
    explicit IberiaFleetTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetTariffInput& in) const;
    double rateReserveByRoute(const IberiaFleetTariffInput& in) const;
    double rateCommissionForTerm(const IberiaFleetTariffInput& in) const;
    double rateExcessByRoute(const IberiaFleetTariffInput& in) const;
    double rateReserveForTerm(const IberiaFleetTariffInput& in) const;
    double rateCommission(const IberiaFleetTariffInput& in) const;
    double rateBrokerageByRoute(const IberiaFleetTariffInput& in) const;
    double rateSurcharge(const IberiaFleetTariffInput& in) const;
    double rateLoadingByRoute(const IberiaFleetTariffInput& in) const;
    double rateReserveByClass(const IberiaFleetTariffInput& in) const;
    double rateSurchargeForTerm(const IberiaFleetTariffInput& in) const;
    std::vector<std::string> validate(const IberiaFleetTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
