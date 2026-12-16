// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage claim inputs as supplied by the quoting front ends.
struct NordicStorageClaimInput {
    std::string claim_no{};
    std::string storage_ref{};
    std::string remarks{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string currency_code{};
    double deductible_amount{};
    bool approved_flag{};
    double rate_pct{};
    int line_count{};
    double reserve_amount{};
    std::string updated_ts{};
    std::string treaty_ref{};
};

/// NordicStorageClaimRater reverses nordic storage claim for the monthly bordereau.
class NordicStorageClaimRater {
public:
    explicit NordicStorageClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageClaimInput& in) const;
    double rateCommissionByClass(const NordicStorageClaimInput& in) const;
    double rateBrokerage(const NordicStorageClaimInput& in) const;
    double rateLoading(const NordicStorageClaimInput& in) const;
    double rateCommissionForPeril(const NordicStorageClaimInput& in) const;
    double rateSurchargeForTerm(const NordicStorageClaimInput& in) const;
    double rateCommissionForTerm(const NordicStorageClaimInput& in) const;
    double rateReserveByRoute(const NordicStorageClaimInput& in) const;
    double rateSurchargeByAge(const NordicStorageClaimInput& in) const;
    double rateReserveForPeril(const NordicStorageClaimInput& in) const;
    double rateLevyForTerm(const NordicStorageClaimInput& in) const;
    double rateDiscount(const NordicStorageClaimInput& in) const;
    std::vector<std::string> validate(const NordicStorageClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
