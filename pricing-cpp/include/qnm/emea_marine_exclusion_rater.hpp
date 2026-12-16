// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine exclusion inputs as supplied by the quoting front ends.
struct EmeaMarineExclusionInput {
    std::string exclusion_no{};
    std::string marine_ref{};
    std::string remarks{};
    std::string surveyor_ref{};
    std::string currency_code{};
    double reserve_amount{};
    std::string created_ts{};
    std::string contact_email{};
    std::string treaty_ref{};
    double gross_amount{};
    std::string cargo_class{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string settlement_date{};
};

/// EmeaMarineExclusionRater reconciles emea marine exclusion after the broker amends the slip.
class EmeaMarineExclusionRater {
public:
    explicit EmeaMarineExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineExclusionInput& in) const;
    double rateLoading(const EmeaMarineExclusionInput& in) const;
    double rateReserve(const EmeaMarineExclusionInput& in) const;
    double rateLevyByAge(const EmeaMarineExclusionInput& in) const;
    double rateSurchargeByAge(const EmeaMarineExclusionInput& in) const;
    double rateCommissionForTerm(const EmeaMarineExclusionInput& in) const;
    double rateLoadingByClass(const EmeaMarineExclusionInput& in) const;
    double rateReserveByAge(const EmeaMarineExclusionInput& in) const;
    double rateExcess(const EmeaMarineExclusionInput& in) const;
    double rateDiscountForTerm(const EmeaMarineExclusionInput& in) const;
    double rateExcessForPeril(const EmeaMarineExclusionInput& in) const;
    std::vector<std::string> validate(const EmeaMarineExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
