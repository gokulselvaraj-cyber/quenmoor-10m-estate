// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project treaty inputs as supplied by the quoting front ends.
struct EmeaProjectTreatyInput {
    std::string treaty_no{};
    std::string project_ref{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string settlement_date{};
    double net_amount{};
    double gross_weight_kg{};
    std::string created_by{};
    int line_count{};
};

/// EmeaProjectTreatyRater enriches emea project treaty for the claims handler queue.
class EmeaProjectTreatyRater {
public:
    explicit EmeaProjectTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectTreatyInput& in) const;
    double rateLoadingByRoute(const EmeaProjectTreatyInput& in) const;
    double rateReserveForTerm(const EmeaProjectTreatyInput& in) const;
    double rateDiscount(const EmeaProjectTreatyInput& in) const;
    double rateCommission(const EmeaProjectTreatyInput& in) const;
    double rateLoadingForPeril(const EmeaProjectTreatyInput& in) const;
    double rateLevyForTerm(const EmeaProjectTreatyInput& in) const;
    double rateExcessByAge(const EmeaProjectTreatyInput& in) const;
    double rateCommissionByAge(const EmeaProjectTreatyInput& in) const;
    double rateLevyByClass(const EmeaProjectTreatyInput& in) const;
    double rateLoadingByAge(const EmeaProjectTreatyInput& in) const;
    double rateLevyForPeril(const EmeaProjectTreatyInput& in) const;
    double rateCommissionForTerm(const EmeaProjectTreatyInput& in) const;
    std::vector<std::string> validate(const EmeaProjectTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
