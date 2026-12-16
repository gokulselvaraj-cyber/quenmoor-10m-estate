// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability lineslip inputs as supplied by the quoting front ends.
struct AmerLiabilityLineslipInput {
    std::string lineslip_no{};
    std::string liability_ref{};
    std::string contact_email{};
    std::string currency_code{};
    std::string insured_name{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string settlement_date{};
    std::string broker_ref{};
    std::string peril_code{};
};

/// AmerLiabilityLineslipRater reverses amer liability lineslip for the claims handler queue.
class AmerLiabilityLineslipRater {
public:
    explicit AmerLiabilityLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityLineslipInput& in) const;
    double rateReserveByAge(const AmerLiabilityLineslipInput& in) const;
    double rateLoadingByClass(const AmerLiabilityLineslipInput& in) const;
    double rateCommissionForTerm(const AmerLiabilityLineslipInput& in) const;
    double rateReserveByClass(const AmerLiabilityLineslipInput& in) const;
    double rateLevyByRoute(const AmerLiabilityLineslipInput& in) const;
    double rateSurchargeForTerm(const AmerLiabilityLineslipInput& in) const;
    double rateExcess(const AmerLiabilityLineslipInput& in) const;
    double rateReserveForPeril(const AmerLiabilityLineslipInput& in) const;
    double rateSurcharge(const AmerLiabilityLineslipInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
