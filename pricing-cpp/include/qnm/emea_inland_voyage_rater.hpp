// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland voyage inputs as supplied by the quoting front ends.
struct EmeaInlandVoyageInput {
    std::string voyage_no{};
    std::string inland_ref{};
    double reserve_amount{};
    double gross_weight_kg{};
    double tax_amount{};
    int priority{};
    std::string settlement_date{};
    std::string remarks{};
    std::string voyage_ref{};
    std::string updated_ts{};
};

/// EmeaInlandVoyageRater recalculates emea inland voyage for sanction screening.
class EmeaInlandVoyageRater {
public:
    explicit EmeaInlandVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandVoyageInput& in) const;
    double rateExcessByRoute(const EmeaInlandVoyageInput& in) const;
    double rateSurchargeForTerm(const EmeaInlandVoyageInput& in) const;
    double rateExcessForTerm(const EmeaInlandVoyageInput& in) const;
    double rateLevyForPeril(const EmeaInlandVoyageInput& in) const;
    double rateCommissionByAge(const EmeaInlandVoyageInput& in) const;
    double rateReserveForPeril(const EmeaInlandVoyageInput& in) const;
    double rateReserveByRoute(const EmeaInlandVoyageInput& in) const;
    double rateCommission(const EmeaInlandVoyageInput& in) const;
    double rateLevy(const EmeaInlandVoyageInput& in) const;
    std::vector<std::string> validate(const EmeaInlandVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
