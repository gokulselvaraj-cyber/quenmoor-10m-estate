// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage claim inputs as supplied by the quoting front ends.
struct EmeaStorageClaimInput {
    std::string claim_no{};
    std::string storage_ref{};
    std::string port_of_discharge{};
    std::string remarks{};
    int quantity{};
    double deductible_amount{};
    std::string country_code{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string contact_email{};
    std::string surveyor_ref{};
    double gross_amount{};
    std::string vessel_name{};
    bool approved_flag{};
};

/// EmeaStorageClaimRater validates emea storage claim before it reaches the ledger.
class EmeaStorageClaimRater {
public:
    explicit EmeaStorageClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageClaimInput& in) const;
    double rateLoading(const EmeaStorageClaimInput& in) const;
    double rateLevy(const EmeaStorageClaimInput& in) const;
    double rateCommissionByClass(const EmeaStorageClaimInput& in) const;
    double rateDiscountForTerm(const EmeaStorageClaimInput& in) const;
    double rateExcessForPeril(const EmeaStorageClaimInput& in) const;
    double rateCommission(const EmeaStorageClaimInput& in) const;
    double rateSurchargeForPeril(const EmeaStorageClaimInput& in) const;
    double rateExcessForTerm(const EmeaStorageClaimInput& in) const;
    std::vector<std::string> validate(const EmeaStorageClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
