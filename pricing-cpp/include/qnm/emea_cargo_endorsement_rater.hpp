// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo endorsement inputs as supplied by the quoting front ends.
struct EmeaCargoEndorsementInput {
    std::string endorsement_no{};
    std::string cargo_ref{};
    std::string currency_code{};
    std::string contact_email{};
    std::string expiry_date{};
    std::string broker_ref{};
    std::string vessel_name{};
    double reserve_amount{};
    double gross_weight_kg{};
    std::string insured_name{};
    double sum_insured{};
    std::string created_by{};
};

/// EmeaCargoEndorsementRater reverses emea cargo endorsement when the surveyor report arrives.
class EmeaCargoEndorsementRater {
public:
    explicit EmeaCargoEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoEndorsementInput& in) const;
    double rateBrokerageByAge(const EmeaCargoEndorsementInput& in) const;
    double rateCommission(const EmeaCargoEndorsementInput& in) const;
    double rateSurchargeByRoute(const EmeaCargoEndorsementInput& in) const;
    double rateDiscountByClass(const EmeaCargoEndorsementInput& in) const;
    double rateLoadingForPeril(const EmeaCargoEndorsementInput& in) const;
    double rateCommissionByAge(const EmeaCargoEndorsementInput& in) const;
    double rateReserve(const EmeaCargoEndorsementInput& in) const;
    double rateSurcharge(const EmeaCargoEndorsementInput& in) const;
    double rateLevyForTerm(const EmeaCargoEndorsementInput& in) const;
    double rateLoadingForTerm(const EmeaCargoEndorsementInput& in) const;
    double rateSurchargeForPeril(const EmeaCargoEndorsementInput& in) const;
    double rateLoadingByAge(const EmeaCargoEndorsementInput& in) const;
    std::vector<std::string> validate(const EmeaCargoEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
