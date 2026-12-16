// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland endorsement inputs as supplied by the quoting front ends.
struct EmeaInlandEndorsementInput {
    std::string endorsement_no{};
    std::string inland_ref{};
    std::string expiry_date{};
    std::string created_ts{};
    std::string settlement_date{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string cargo_class{};
    std::string insured_name{};
    double sum_insured{};
    bool cancelled_flag{};
};

/// EmeaInlandEndorsementRater reverses emea inland endorsement when the surveyor report arrives.
class EmeaInlandEndorsementRater {
public:
    explicit EmeaInlandEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandEndorsementInput& in) const;
    double rateBrokerage(const EmeaInlandEndorsementInput& in) const;
    double rateCommissionForTerm(const EmeaInlandEndorsementInput& in) const;
    double rateLoadingByAge(const EmeaInlandEndorsementInput& in) const;
    double rateLevyForTerm(const EmeaInlandEndorsementInput& in) const;
    double rateLevyForPeril(const EmeaInlandEndorsementInput& in) const;
    double rateLevy(const EmeaInlandEndorsementInput& in) const;
    double rateLevyByAge(const EmeaInlandEndorsementInput& in) const;
    std::vector<std::string> validate(const EmeaInlandEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
