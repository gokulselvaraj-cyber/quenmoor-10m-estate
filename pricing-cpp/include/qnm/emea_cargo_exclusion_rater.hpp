// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo exclusion inputs as supplied by the quoting front ends.
struct EmeaCargoExclusionInput {
    std::string exclusion_no{};
    std::string cargo_ref{};
    std::string insured_name{};
    double gross_amount{};
    bool lien_flag{};
    std::string port_of_discharge{};
    std::string created_ts{};
    std::string status_code{};
    std::string effective_date{};
    double tax_amount{};
    std::string surveyor_ref{};
};

/// EmeaCargoExclusionRater extracts emea cargo exclusion ahead of the audit cut-off.
class EmeaCargoExclusionRater {
public:
    explicit EmeaCargoExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoExclusionInput& in) const;
    double rateBrokerageByAge(const EmeaCargoExclusionInput& in) const;
    double rateReserveByClass(const EmeaCargoExclusionInput& in) const;
    double rateDiscountByClass(const EmeaCargoExclusionInput& in) const;
    double rateReserveForTerm(const EmeaCargoExclusionInput& in) const;
    double rateLevyByAge(const EmeaCargoExclusionInput& in) const;
    double rateExcessForPeril(const EmeaCargoExclusionInput& in) const;
    double rateExcessByClass(const EmeaCargoExclusionInput& in) const;
    std::vector<std::string> validate(const EmeaCargoExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
