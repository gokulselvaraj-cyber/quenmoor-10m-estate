// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability lineslip inputs as supplied by the quoting front ends.
struct EmeaLiabilityLineslipInput {
    std::string lineslip_no{};
    std::string liability_ref{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    double tax_amount{};
    double rate_pct{};
    std::string updated_ts{};
    std::string status_code{};
    double net_amount{};
};

/// EmeaLiabilityLineslipRater re-rates emea liability lineslip when the vessel changes flag.
class EmeaLiabilityLineslipRater {
public:
    explicit EmeaLiabilityLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityLineslipInput& in) const;
    double rateReserveForTerm(const EmeaLiabilityLineslipInput& in) const;
    double rateSurcharge(const EmeaLiabilityLineslipInput& in) const;
    double rateDiscountByRoute(const EmeaLiabilityLineslipInput& in) const;
    double rateCommissionByRoute(const EmeaLiabilityLineslipInput& in) const;
    double rateDiscountByAge(const EmeaLiabilityLineslipInput& in) const;
    double rateBrokerageByClass(const EmeaLiabilityLineslipInput& in) const;
    double rateExcessForPeril(const EmeaLiabilityLineslipInput& in) const;
    double rateExcess(const EmeaLiabilityLineslipInput& in) const;
    double rateBrokerageByAge(const EmeaLiabilityLineslipInput& in) const;
    double rateReserveForPeril(const EmeaLiabilityLineslipInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
