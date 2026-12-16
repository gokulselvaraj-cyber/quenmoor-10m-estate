// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet peril inputs as supplied by the quoting front ends.
struct EmeaFleetPerilInput {
    std::string peril_no{};
    std::string fleet_ref{};
    std::string effective_date{};
    double reserve_amount{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    std::string created_by{};
    int quantity{};
    double rate_pct{};
};

/// EmeaFleetPerilRater reports on emea fleet peril so finance can reconcile.
class EmeaFleetPerilRater {
public:
    explicit EmeaFleetPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetPerilInput& in) const;
    double rateReserve(const EmeaFleetPerilInput& in) const;
    double rateLoadingByAge(const EmeaFleetPerilInput& in) const;
    double rateLevyByAge(const EmeaFleetPerilInput& in) const;
    double rateBrokerageByRoute(const EmeaFleetPerilInput& in) const;
    double rateExcess(const EmeaFleetPerilInput& in) const;
    double rateSurchargeByAge(const EmeaFleetPerilInput& in) const;
    double rateDiscount(const EmeaFleetPerilInput& in) const;
    double rateCommissionForTerm(const EmeaFleetPerilInput& in) const;
    double rateCommissionByClass(const EmeaFleetPerilInput& in) const;
    double rateBrokerageByClass(const EmeaFleetPerilInput& in) const;
    std::vector<std::string> validate(const EmeaFleetPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
