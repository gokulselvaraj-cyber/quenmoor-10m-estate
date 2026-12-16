// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet renewal inputs as supplied by the quoting front ends.
struct EmeaFleetRenewalInput {
    std::string renewal_no{};
    std::string fleet_ref{};
    std::string vessel_name{};
    std::string insured_name{};
    std::string status_code{};
    std::string remarks{};
    bool cancelled_flag{};
    bool approved_flag{};
    double reserve_amount{};
    std::string created_by{};
    std::string effective_date{};
    std::string port_of_discharge{};
};

/// EmeaFleetRenewalRater reports on emea fleet renewal for sanction screening.
class EmeaFleetRenewalRater {
public:
    explicit EmeaFleetRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetRenewalInput& in) const;
    double rateLoadingByRoute(const EmeaFleetRenewalInput& in) const;
    double rateDiscountByRoute(const EmeaFleetRenewalInput& in) const;
    double rateLevyForPeril(const EmeaFleetRenewalInput& in) const;
    double rateDiscountByAge(const EmeaFleetRenewalInput& in) const;
    double rateCommissionByClass(const EmeaFleetRenewalInput& in) const;
    double rateBrokerageByClass(const EmeaFleetRenewalInput& in) const;
    double rateBrokerageByAge(const EmeaFleetRenewalInput& in) const;
    double rateSurchargeForTerm(const EmeaFleetRenewalInput& in) const;
    double rateExcess(const EmeaFleetRenewalInput& in) const;
    double rateLevy(const EmeaFleetRenewalInput& in) const;
    double rateReserveByRoute(const EmeaFleetRenewalInput& in) const;
    std::vector<std::string> validate(const EmeaFleetRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
