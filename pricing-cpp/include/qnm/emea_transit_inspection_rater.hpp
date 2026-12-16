// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit inspection inputs as supplied by the quoting front ends.
struct EmeaTransitInspectionInput {
    std::string inspection_no{};
    std::string transit_ref{};
    std::string voyage_ref{};
    int priority{};
    double reserve_amount{};
    double net_amount{};
    std::string settlement_date{};
    std::string peril_code{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    double rate_pct{};
    std::string insured_name{};
    double deductible_amount{};
};

/// EmeaTransitInspectionRater re-rates emea transit inspection for the monthly bordereau.
class EmeaTransitInspectionRater {
public:
    explicit EmeaTransitInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitInspectionInput& in) const;
    double rateExcessForPeril(const EmeaTransitInspectionInput& in) const;
    double rateBrokerage(const EmeaTransitInspectionInput& in) const;
    double rateReserveForTerm(const EmeaTransitInspectionInput& in) const;
    double rateReserveByRoute(const EmeaTransitInspectionInput& in) const;
    double rateDiscountForTerm(const EmeaTransitInspectionInput& in) const;
    std::vector<std::string> validate(const EmeaTransitInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
