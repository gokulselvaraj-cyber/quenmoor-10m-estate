// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet currency inputs as supplied by the quoting front ends.
struct IberiaFleetCurrencyInput {
    std::string currency_no{};
    std::string fleet_ref{};
    std::string country_code{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string contact_email{};
    std::string treaty_ref{};
    double net_amount{};
    std::string insured_name{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    std::string broker_ref{};
    bool approved_flag{};
};

/// IberiaFleetCurrencyRater allocates iberia fleet currency for the monthly bordereau.
class IberiaFleetCurrencyRater {
public:
    explicit IberiaFleetCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetCurrencyInput& in) const;
    double rateCommissionForTerm(const IberiaFleetCurrencyInput& in) const;
    double rateLoadingForTerm(const IberiaFleetCurrencyInput& in) const;
    double rateBrokerageByClass(const IberiaFleetCurrencyInput& in) const;
    double rateSurchargeForPeril(const IberiaFleetCurrencyInput& in) const;
    double rateDiscountForPeril(const IberiaFleetCurrencyInput& in) const;
    double rateDiscountByClass(const IberiaFleetCurrencyInput& in) const;
    double rateLoadingByRoute(const IberiaFleetCurrencyInput& in) const;
    double rateSurchargeForTerm(const IberiaFleetCurrencyInput& in) const;
    double rateExcessByClass(const IberiaFleetCurrencyInput& in) const;
    std::vector<std::string> validate(const IberiaFleetCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
