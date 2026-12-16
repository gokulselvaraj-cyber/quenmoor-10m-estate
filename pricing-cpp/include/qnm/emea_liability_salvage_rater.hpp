// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability salvage inputs as supplied by the quoting front ends.
struct EmeaLiabilitySalvageInput {
    std::string salvage_no{};
    std::string liability_ref{};
    int line_count{};
    std::string peril_code{};
    double reserve_amount{};
    int quantity{};
    std::string surveyor_ref{};
    double rate_pct{};
    bool lien_flag{};
    int container_count{};
    std::string insured_name{};
};

/// EmeaLiabilitySalvageRater re-rates emea liability salvage for the nightly close.
class EmeaLiabilitySalvageRater {
public:
    explicit EmeaLiabilitySalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilitySalvageInput& in) const;
    double rateDiscountByClass(const EmeaLiabilitySalvageInput& in) const;
    double rateDiscountByAge(const EmeaLiabilitySalvageInput& in) const;
    double rateExcessByAge(const EmeaLiabilitySalvageInput& in) const;
    double rateCommission(const EmeaLiabilitySalvageInput& in) const;
    double rateReserveForPeril(const EmeaLiabilitySalvageInput& in) const;
    double rateLevy(const EmeaLiabilitySalvageInput& in) const;
    double rateLoadingByRoute(const EmeaLiabilitySalvageInput& in) const;
    double rateBrokerageByClass(const EmeaLiabilitySalvageInput& in) const;
    double rateReserveByClass(const EmeaLiabilitySalvageInput& in) const;
    double rateExcessForPeril(const EmeaLiabilitySalvageInput& in) const;
    double rateDiscountForPeril(const EmeaLiabilitySalvageInput& in) const;
    double rateLevyByRoute(const EmeaLiabilitySalvageInput& in) const;
    double rateDiscountForTerm(const EmeaLiabilitySalvageInput& in) const;
    double rateReserveForTerm(const EmeaLiabilitySalvageInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilitySalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
