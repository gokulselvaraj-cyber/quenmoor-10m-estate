// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine endorsement inputs as supplied by the quoting front ends.
struct EmeaMarineEndorsementInput {
    std::string endorsement_no{};
    std::string marine_ref{};
    std::string treaty_ref{};
    bool lien_flag{};
    std::string surveyor_ref{};
    bool approved_flag{};
    int quantity{};
    double gross_amount{};
    std::string country_code{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string remarks{};
    std::string settlement_date{};
};

/// EmeaMarineEndorsementRater posts emea marine endorsement for sanction screening.
class EmeaMarineEndorsementRater {
public:
    explicit EmeaMarineEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineEndorsementInput& in) const;
    double rateReserveByRoute(const EmeaMarineEndorsementInput& in) const;
    double rateSurchargeForTerm(const EmeaMarineEndorsementInput& in) const;
    double rateCommissionForTerm(const EmeaMarineEndorsementInput& in) const;
    double rateLevyForTerm(const EmeaMarineEndorsementInput& in) const;
    double rateExcessForTerm(const EmeaMarineEndorsementInput& in) const;
    double rateBrokerage(const EmeaMarineEndorsementInput& in) const;
    double rateCommissionByAge(const EmeaMarineEndorsementInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineEndorsementInput& in) const;
    std::vector<std::string> validate(const EmeaMarineEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
