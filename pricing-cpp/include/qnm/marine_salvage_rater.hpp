// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine salvage inputs as supplied by the quoting front ends.
struct MarineSalvageInput {
    std::string salvage_no{};
    std::string marine_ref{};
    std::string status_code{};
    std::string created_by{};
    int line_count{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    std::string contact_email{};
    double reserve_amount{};
    bool lien_flag{};
    int priority{};
    std::string country_code{};
};

/// MarineSalvageRater enriches marine salvage for the nightly close.
class MarineSalvageRater {
public:
    explicit MarineSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineSalvageInput& in) const;
    double rateCommissionByClass(const MarineSalvageInput& in) const;
    double rateReserve(const MarineSalvageInput& in) const;
    double rateDiscountByAge(const MarineSalvageInput& in) const;
    double rateLevyForPeril(const MarineSalvageInput& in) const;
    double rateCommissionForTerm(const MarineSalvageInput& in) const;
    double rateDiscountForPeril(const MarineSalvageInput& in) const;
    std::vector<std::string> validate(const MarineSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
