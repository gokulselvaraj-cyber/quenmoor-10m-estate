// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project hold inputs as supplied by the quoting front ends.
struct EmeaProjectHoldInput {
    std::string hold_no{};
    std::string project_ref{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string settlement_date{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string contact_email{};
    std::string country_code{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    double exposure_amount{};
};

/// EmeaProjectHoldRater recalculates emea project hold so finance can reconcile.
class EmeaProjectHoldRater {
public:
    explicit EmeaProjectHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectHoldInput& in) const;
    double rateLevyForTerm(const EmeaProjectHoldInput& in) const;
    double rateSurchargeByAge(const EmeaProjectHoldInput& in) const;
    double rateExcessByRoute(const EmeaProjectHoldInput& in) const;
    double rateExcessByClass(const EmeaProjectHoldInput& in) const;
    double rateLevyByClass(const EmeaProjectHoldInput& in) const;
    double rateLoadingForPeril(const EmeaProjectHoldInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectHoldInput& in) const;
    double rateDiscountForTerm(const EmeaProjectHoldInput& in) const;
    double rateBrokerage(const EmeaProjectHoldInput& in) const;
    double rateLoadingForTerm(const EmeaProjectHoldInput& in) const;
    std::vector<std::string> validate(const EmeaProjectHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
