// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage referral inputs as supplied by the quoting front ends.
struct EmeaStorageReferralInput {
    std::string referral_no{};
    std::string storage_ref{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string contact_email{};
    std::string treaty_ref{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string settlement_date{};
    int priority{};
    double deductible_amount{};
    std::string insured_name{};
    std::string cargo_class{};
};

/// EmeaStorageReferralRater allocates emea storage referral for the quarter-end accrual.
class EmeaStorageReferralRater {
public:
    explicit EmeaStorageReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageReferralInput& in) const;
    double rateCommissionByClass(const EmeaStorageReferralInput& in) const;
    double rateLoadingByClass(const EmeaStorageReferralInput& in) const;
    double rateLevyByRoute(const EmeaStorageReferralInput& in) const;
    double rateBrokerageByClass(const EmeaStorageReferralInput& in) const;
    double rateSurcharge(const EmeaStorageReferralInput& in) const;
    double rateSurchargeForPeril(const EmeaStorageReferralInput& in) const;
    double rateExcess(const EmeaStorageReferralInput& in) const;
    double rateSurchargeByRoute(const EmeaStorageReferralInput& in) const;
    double rateLevy(const EmeaStorageReferralInput& in) const;
    double rateLevyByAge(const EmeaStorageReferralInput& in) const;
    double rateBrokerageByRoute(const EmeaStorageReferralInput& in) const;
    double rateCommissionByRoute(const EmeaStorageReferralInput& in) const;
    double rateDiscountByRoute(const EmeaStorageReferralInput& in) const;
    std::vector<std::string> validate(const EmeaStorageReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
