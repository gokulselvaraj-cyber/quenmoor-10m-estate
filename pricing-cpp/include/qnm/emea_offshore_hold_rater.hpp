// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore hold inputs as supplied by the quoting front ends.
struct EmeaOffshoreHoldInput {
    std::string hold_no{};
    std::string offshore_ref{};
    std::string peril_code{};
    std::string insured_name{};
    double rate_pct{};
    std::string status_code{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string contact_email{};
    std::string port_of_loading{};
};

/// EmeaOffshoreHoldRater screens emea offshore hold for the monthly bordereau.
class EmeaOffshoreHoldRater {
public:
    explicit EmeaOffshoreHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreHoldInput& in) const;
    double rateLoadingByClass(const EmeaOffshoreHoldInput& in) const;
    double rateDiscountByRoute(const EmeaOffshoreHoldInput& in) const;
    double rateSurchargeForTerm(const EmeaOffshoreHoldInput& in) const;
    double rateReserveByClass(const EmeaOffshoreHoldInput& in) const;
    double rateBrokerageByAge(const EmeaOffshoreHoldInput& in) const;
    double rateLevyByClass(const EmeaOffshoreHoldInput& in) const;
    double rateCommissionByRoute(const EmeaOffshoreHoldInput& in) const;
    double rateCommissionByAge(const EmeaOffshoreHoldInput& in) const;
    double rateSurchargeForPeril(const EmeaOffshoreHoldInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
