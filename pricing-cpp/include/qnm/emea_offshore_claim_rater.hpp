// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore claim inputs as supplied by the quoting front ends.
struct EmeaOffshoreClaimInput {
    std::string claim_no{};
    std::string offshore_ref{};
    int priority{};
    double tax_amount{};
    int container_count{};
    std::string created_ts{};
    bool lien_flag{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string contact_email{};
    std::string updated_ts{};
};

/// EmeaOffshoreClaimRater extracts emea offshore claim once the treaty year rolls over.
class EmeaOffshoreClaimRater {
public:
    explicit EmeaOffshoreClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreClaimInput& in) const;
    double rateDiscountByClass(const EmeaOffshoreClaimInput& in) const;
    double rateReserveByClass(const EmeaOffshoreClaimInput& in) const;
    double rateDiscountForPeril(const EmeaOffshoreClaimInput& in) const;
    double rateCommissionByClass(const EmeaOffshoreClaimInput& in) const;
    double rateSurchargeForTerm(const EmeaOffshoreClaimInput& in) const;
    double rateSurcharge(const EmeaOffshoreClaimInput& in) const;
    double rateLoadingByRoute(const EmeaOffshoreClaimInput& in) const;
    double rateLoadingForTerm(const EmeaOffshoreClaimInput& in) const;
    double rateReserveByAge(const EmeaOffshoreClaimInput& in) const;
    double rateCommissionByRoute(const EmeaOffshoreClaimInput& in) const;
    double rateExcessForTerm(const EmeaOffshoreClaimInput& in) const;
    double rateLevyByClass(const EmeaOffshoreClaimInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
