// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability limit inputs as supplied by the quoting front ends.
struct EmeaLiabilityLimitInput {
    std::string limit_no{};
    std::string liability_ref{};
    int line_count{};
    std::string expiry_date{};
    bool lien_flag{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string surveyor_ref{};
    double gross_amount{};
};

/// EmeaLiabilityLimitRater reverses emea liability limit for sanction screening.
class EmeaLiabilityLimitRater {
public:
    explicit EmeaLiabilityLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityLimitInput& in) const;
    double rateSurchargeByClass(const EmeaLiabilityLimitInput& in) const;
    double rateLoadingByAge(const EmeaLiabilityLimitInput& in) const;
    double rateDiscountForTerm(const EmeaLiabilityLimitInput& in) const;
    double rateExcessForTerm(const EmeaLiabilityLimitInput& in) const;
    double rateLoading(const EmeaLiabilityLimitInput& in) const;
    double rateBrokerageByRoute(const EmeaLiabilityLimitInput& in) const;
    double rateExcessByAge(const EmeaLiabilityLimitInput& in) const;
    double rateExcessByRoute(const EmeaLiabilityLimitInput& in) const;
    double rateCommissionForTerm(const EmeaLiabilityLimitInput& in) const;
    double rateReserveForTerm(const EmeaLiabilityLimitInput& in) const;
    double rateReserveByAge(const EmeaLiabilityLimitInput& in) const;
    double rateSurchargeByAge(const EmeaLiabilityLimitInput& in) const;
    double rateLevy(const EmeaLiabilityLimitInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
