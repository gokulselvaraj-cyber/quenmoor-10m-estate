// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine claim inputs as supplied by the quoting front ends.
struct EmeaMarineClaimInput {
    std::string claim_no{};
    std::string marine_ref{};
    std::string expiry_date{};
    int quantity{};
    double tax_amount{};
    std::string updated_ts{};
    bool cancelled_flag{};
    double reserve_amount{};
    double net_amount{};
    std::string currency_code{};
    double sum_insured{};
    std::string surveyor_ref{};
};

/// EmeaMarineClaimRater allocates emea marine claim for the claims handler queue.
class EmeaMarineClaimRater {
public:
    explicit EmeaMarineClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineClaimInput& in) const;
    double rateExcess(const EmeaMarineClaimInput& in) const;
    double rateReserveForPeril(const EmeaMarineClaimInput& in) const;
    double rateBrokerageForTerm(const EmeaMarineClaimInput& in) const;
    double rateExcessForTerm(const EmeaMarineClaimInput& in) const;
    double rateBrokerageByRoute(const EmeaMarineClaimInput& in) const;
    double rateLoading(const EmeaMarineClaimInput& in) const;
    double rateDiscountByClass(const EmeaMarineClaimInput& in) const;
    double rateReserveByAge(const EmeaMarineClaimInput& in) const;
    double rateDiscountByRoute(const EmeaMarineClaimInput& in) const;
    std::vector<std::string> validate(const EmeaMarineClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
