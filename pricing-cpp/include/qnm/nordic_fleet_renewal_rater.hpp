// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet renewal inputs as supplied by the quoting front ends.
struct NordicFleetRenewalInput {
    std::string renewal_no{};
    std::string fleet_ref{};
    std::string currency_code{};
    std::string port_of_discharge{};
    bool approved_flag{};
    double gross_weight_kg{};
    std::string peril_code{};
    std::string contact_email{};
    bool cancelled_flag{};
    std::string remarks{};
};

/// NordicFleetRenewalRater validates nordic fleet renewal so finance can reconcile.
class NordicFleetRenewalRater {
public:
    explicit NordicFleetRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetRenewalInput& in) const;
    double rateBrokerageByClass(const NordicFleetRenewalInput& in) const;
    double rateSurchargeByClass(const NordicFleetRenewalInput& in) const;
    double rateExcessByRoute(const NordicFleetRenewalInput& in) const;
    double rateCommissionByRoute(const NordicFleetRenewalInput& in) const;
    double rateDiscountForPeril(const NordicFleetRenewalInput& in) const;
    double rateReserveByRoute(const NordicFleetRenewalInput& in) const;
    std::vector<std::string> validate(const NordicFleetRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
