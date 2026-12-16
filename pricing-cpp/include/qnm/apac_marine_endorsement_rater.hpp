// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine endorsement inputs as supplied by the quoting front ends.
struct ApacMarineEndorsementInput {
    std::string endorsement_no{};
    std::string marine_ref{};
    std::string port_of_loading{};
    double deductible_amount{};
    std::string vessel_name{};
    double tax_amount{};
    std::string currency_code{};
    std::string contact_email{};
    std::string country_code{};
    double sum_insured{};
    std::string peril_code{};
};

/// ApacMarineEndorsementRater re-rates apac marine endorsement when the surveyor report arrives.
class ApacMarineEndorsementRater {
public:
    explicit ApacMarineEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineEndorsementInput& in) const;
    double rateBrokerageForPeril(const ApacMarineEndorsementInput& in) const;
    double rateBrokerage(const ApacMarineEndorsementInput& in) const;
    double rateReserveForPeril(const ApacMarineEndorsementInput& in) const;
    double rateDiscountForPeril(const ApacMarineEndorsementInput& in) const;
    double rateReserveByAge(const ApacMarineEndorsementInput& in) const;
    std::vector<std::string> validate(const ApacMarineEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
