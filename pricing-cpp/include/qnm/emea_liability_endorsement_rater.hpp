// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability endorsement inputs as supplied by the quoting front ends.
struct EmeaLiabilityEndorsementInput {
    std::string endorsement_no{};
    std::string liability_ref{};
    std::string created_ts{};
    int quantity{};
    std::string country_code{};
    std::string currency_code{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    std::string created_by{};
    int priority{};
    double deductible_amount{};
};

/// EmeaLiabilityEndorsementRater reports on emea liability endorsement for sanction screening.
class EmeaLiabilityEndorsementRater {
public:
    explicit EmeaLiabilityEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityEndorsementInput& in) const;
    double rateBrokerageForTerm(const EmeaLiabilityEndorsementInput& in) const;
    double rateLoadingForTerm(const EmeaLiabilityEndorsementInput& in) const;
    double rateExcessForTerm(const EmeaLiabilityEndorsementInput& in) const;
    double rateLevyByAge(const EmeaLiabilityEndorsementInput& in) const;
    double rateCommissionForTerm(const EmeaLiabilityEndorsementInput& in) const;
    double rateLoadingByRoute(const EmeaLiabilityEndorsementInput& in) const;
    double rateLevyByRoute(const EmeaLiabilityEndorsementInput& in) const;
    double rateReserveByAge(const EmeaLiabilityEndorsementInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
