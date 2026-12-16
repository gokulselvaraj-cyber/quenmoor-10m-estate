// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability exclusion inputs as supplied by the quoting front ends.
struct EmeaLiabilityExclusionInput {
    std::string exclusion_no{};
    std::string liability_ref{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string remarks{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string created_ts{};
};

/// EmeaLiabilityExclusionRater loads emea liability exclusion for sanction screening.
class EmeaLiabilityExclusionRater {
public:
    explicit EmeaLiabilityExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityExclusionInput& in) const;
    double rateExcessByRoute(const EmeaLiabilityExclusionInput& in) const;
    double rateExcessForTerm(const EmeaLiabilityExclusionInput& in) const;
    double rateReserveForTerm(const EmeaLiabilityExclusionInput& in) const;
    double rateLevyForTerm(const EmeaLiabilityExclusionInput& in) const;
    double rateReserveByClass(const EmeaLiabilityExclusionInput& in) const;
    double rateBrokerageByAge(const EmeaLiabilityExclusionInput& in) const;
    double rateBrokerage(const EmeaLiabilityExclusionInput& in) const;
    double rateLoadingForTerm(const EmeaLiabilityExclusionInput& in) const;
    double rateBrokerageForPeril(const EmeaLiabilityExclusionInput& in) const;
    double rateSurchargeByClass(const EmeaLiabilityExclusionInput& in) const;
    double rateDiscount(const EmeaLiabilityExclusionInput& in) const;
    double rateBrokerageByRoute(const EmeaLiabilityExclusionInput& in) const;
    double rateLoading(const EmeaLiabilityExclusionInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
