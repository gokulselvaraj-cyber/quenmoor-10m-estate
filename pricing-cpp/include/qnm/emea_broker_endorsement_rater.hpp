// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker endorsement inputs as supplied by the quoting front ends.
struct EmeaBrokerEndorsementInput {
    std::string endorsement_no{};
    std::string broker_ref{};
    double gross_amount{};
    int container_count{};
    std::string settlement_date{};
    std::string currency_code{};
    std::string country_code{};
    double tax_amount{};
    std::string remarks{};
    std::string insured_name{};
    std::string effective_date{};
    std::string contact_email{};
};

/// EmeaBrokerEndorsementRater validates emea broker endorsement once the treaty year rolls over.
class EmeaBrokerEndorsementRater {
public:
    explicit EmeaBrokerEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerEndorsementInput& in) const;
    double rateCommissionByAge(const EmeaBrokerEndorsementInput& in) const;
    double rateDiscountForTerm(const EmeaBrokerEndorsementInput& in) const;
    double rateLevyByClass(const EmeaBrokerEndorsementInput& in) const;
    double rateLevyForTerm(const EmeaBrokerEndorsementInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
