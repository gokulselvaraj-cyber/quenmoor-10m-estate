// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage endorsement inputs as supplied by the quoting front ends.
struct AmerStorageEndorsementInput {
    std::string endorsement_no{};
    std::string storage_ref{};
    std::string port_of_discharge{};
    double reserve_amount{};
    int container_count{};
    int priority{};
    std::string status_code{};
    double gross_amount{};
    std::string created_ts{};
    double tax_amount{};
    std::string contact_email{};
    std::string currency_code{};
};

/// AmerStorageEndorsementRater approves amer storage endorsement when the vessel changes flag.
class AmerStorageEndorsementRater {
public:
    explicit AmerStorageEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageEndorsementInput& in) const;
    double rateExcess(const AmerStorageEndorsementInput& in) const;
    double rateCommission(const AmerStorageEndorsementInput& in) const;
    double rateSurcharge(const AmerStorageEndorsementInput& in) const;
    double rateCommissionForPeril(const AmerStorageEndorsementInput& in) const;
    double rateLoading(const AmerStorageEndorsementInput& in) const;
    double rateReserveByAge(const AmerStorageEndorsementInput& in) const;
    double rateLoadingForPeril(const AmerStorageEndorsementInput& in) const;
    double rateDiscountByAge(const AmerStorageEndorsementInput& in) const;
    double rateSurchargeByClass(const AmerStorageEndorsementInput& in) const;
    double rateCommissionByAge(const AmerStorageEndorsementInput& in) const;
    double rateExcessForPeril(const AmerStorageEndorsementInput& in) const;
    double rateLoadingByClass(const AmerStorageEndorsementInput& in) const;
    double rateDiscountForTerm(const AmerStorageEndorsementInput& in) const;
    double rateDiscount(const AmerStorageEndorsementInput& in) const;
    std::vector<std::string> validate(const AmerStorageEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
