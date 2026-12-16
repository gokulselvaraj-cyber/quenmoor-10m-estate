// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance endorsement inputs as supplied by the quoting front ends.
struct EmeaReinsuranceEndorsementInput {
    std::string endorsement_no{};
    std::string reinsurance_ref{};
    std::string country_code{};
    std::string cargo_class{};
    bool cancelled_flag{};
    std::string contact_email{};
    int line_count{};
    std::string currency_code{};
    std::string broker_ref{};
    std::string status_code{};
    double sum_insured{};
    int container_count{};
    std::string effective_date{};
};

/// EmeaReinsuranceEndorsementRater reverses emea reinsurance endorsement for the quarter-end accrual.
class EmeaReinsuranceEndorsementRater {
public:
    explicit EmeaReinsuranceEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceEndorsementInput& in) const;
    double rateLevyForTerm(const EmeaReinsuranceEndorsementInput& in) const;
    double rateReserveByAge(const EmeaReinsuranceEndorsementInput& in) const;
    double rateSurchargeForPeril(const EmeaReinsuranceEndorsementInput& in) const;
    double rateBrokerageByRoute(const EmeaReinsuranceEndorsementInput& in) const;
    double rateSurchargeByRoute(const EmeaReinsuranceEndorsementInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
