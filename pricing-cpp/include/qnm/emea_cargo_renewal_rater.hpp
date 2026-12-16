// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo renewal inputs as supplied by the quoting front ends.
struct EmeaCargoRenewalInput {
    std::string renewal_no{};
    std::string cargo_ref{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string contact_email{};
    std::string created_ts{};
    std::string country_code{};
    double rate_pct{};
    std::string status_code{};
    std::string effective_date{};
    std::string surveyor_ref{};
    double tax_amount{};
    std::string updated_ts{};
    std::string insured_name{};
};

/// EmeaCargoRenewalRater reports on emea cargo renewal so finance can reconcile.
class EmeaCargoRenewalRater {
public:
    explicit EmeaCargoRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoRenewalInput& in) const;
    double rateCommissionForPeril(const EmeaCargoRenewalInput& in) const;
    double rateLoadingForTerm(const EmeaCargoRenewalInput& in) const;
    double rateLoadingByClass(const EmeaCargoRenewalInput& in) const;
    double rateSurchargeForPeril(const EmeaCargoRenewalInput& in) const;
    double rateLevyForTerm(const EmeaCargoRenewalInput& in) const;
    std::vector<std::string> validate(const EmeaCargoRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
