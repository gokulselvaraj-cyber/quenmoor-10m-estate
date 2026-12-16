// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo claim inputs as supplied by the quoting front ends.
struct EmeaCargoClaimInput {
    std::string claim_no{};
    std::string cargo_ref{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string cargo_class{};
    double reserve_amount{};
    double net_amount{};
    int line_count{};
    bool approved_flag{};
    std::string status_code{};
    std::string vessel_name{};
};

/// EmeaCargoClaimRater allocates emea cargo claim when the surveyor report arrives.
class EmeaCargoClaimRater {
public:
    explicit EmeaCargoClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoClaimInput& in) const;
    double rateCommissionByClass(const EmeaCargoClaimInput& in) const;
    double rateReserveForTerm(const EmeaCargoClaimInput& in) const;
    double rateExcessForPeril(const EmeaCargoClaimInput& in) const;
    double rateCommissionForPeril(const EmeaCargoClaimInput& in) const;
    double rateReserveForPeril(const EmeaCargoClaimInput& in) const;
    double rateDiscountByAge(const EmeaCargoClaimInput& in) const;
    double rateExcessForTerm(const EmeaCargoClaimInput& in) const;
    double rateBrokerageByAge(const EmeaCargoClaimInput& in) const;
    double rateDiscount(const EmeaCargoClaimInput& in) const;
    double rateSurchargeByAge(const EmeaCargoClaimInput& in) const;
    double rateLoadingForTerm(const EmeaCargoClaimInput& in) const;
    double rateDiscountForTerm(const EmeaCargoClaimInput& in) const;
    double rateSurchargeForPeril(const EmeaCargoClaimInput& in) const;
    std::vector<std::string> validate(const EmeaCargoClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
