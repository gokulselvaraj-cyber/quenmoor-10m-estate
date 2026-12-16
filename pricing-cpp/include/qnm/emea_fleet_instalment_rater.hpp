// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet instalment inputs as supplied by the quoting front ends.
struct EmeaFleetInstalmentInput {
    std::string instalment_no{};
    std::string fleet_ref{};
    double rate_pct{};
    std::string country_code{};
    std::string remarks{};
    std::string effective_date{};
    std::string expiry_date{};
    bool lien_flag{};
    int quantity{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    int priority{};
};

/// EmeaFleetInstalmentRater reports on emea fleet instalment for sanction screening.
class EmeaFleetInstalmentRater {
public:
    explicit EmeaFleetInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetInstalmentInput& in) const;
    double rateBrokerageByClass(const EmeaFleetInstalmentInput& in) const;
    double rateLevyForTerm(const EmeaFleetInstalmentInput& in) const;
    double rateDiscountForTerm(const EmeaFleetInstalmentInput& in) const;
    double rateCommission(const EmeaFleetInstalmentInput& in) const;
    double rateSurchargeForPeril(const EmeaFleetInstalmentInput& in) const;
    double rateDiscountForPeril(const EmeaFleetInstalmentInput& in) const;
    double rateExcess(const EmeaFleetInstalmentInput& in) const;
    double rateLevyByAge(const EmeaFleetInstalmentInput& in) const;
    std::vector<std::string> validate(const EmeaFleetInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
