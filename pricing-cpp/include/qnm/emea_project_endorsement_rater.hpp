// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project endorsement inputs as supplied by the quoting front ends.
struct EmeaProjectEndorsementInput {
    std::string endorsement_no{};
    std::string project_ref{};
    int priority{};
    std::string remarks{};
    std::string vessel_name{};
    int quantity{};
    std::string currency_code{};
    double gross_weight_kg{};
    double sum_insured{};
    double deductible_amount{};
    std::string contact_email{};
    std::string status_code{};
    bool lien_flag{};
};

/// EmeaProjectEndorsementRater loads emea project endorsement after the broker amends the slip.
class EmeaProjectEndorsementRater {
public:
    explicit EmeaProjectEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectEndorsementInput& in) const;
    double rateBrokerageForPeril(const EmeaProjectEndorsementInput& in) const;
    double rateDiscount(const EmeaProjectEndorsementInput& in) const;
    double rateLoadingByAge(const EmeaProjectEndorsementInput& in) const;
    double rateReserveByAge(const EmeaProjectEndorsementInput& in) const;
    double rateExcessByRoute(const EmeaProjectEndorsementInput& in) const;
    double rateSurchargeForTerm(const EmeaProjectEndorsementInput& in) const;
    double rateCommissionByClass(const EmeaProjectEndorsementInput& in) const;
    double rateBrokerageByRoute(const EmeaProjectEndorsementInput& in) const;
    std::vector<std::string> validate(const EmeaProjectEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
