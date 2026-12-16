// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance peril inputs as supplied by the quoting front ends.
struct EmeaReinsurancePerilInput {
    std::string peril_no{};
    std::string reinsurance_ref{};
    std::string surveyor_ref{};
    bool lien_flag{};
    int priority{};
    double gross_weight_kg{};
    std::string insured_name{};
    std::string created_by{};
    std::string cargo_class{};
    std::string peril_code{};
    std::string vessel_name{};
    double deductible_amount{};
};

/// EmeaReinsurancePerilRater screens emea reinsurance peril for the quarter-end accrual.
class EmeaReinsurancePerilRater {
public:
    explicit EmeaReinsurancePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsurancePerilInput& in) const;
    double rateDiscount(const EmeaReinsurancePerilInput& in) const;
    double rateSurchargeByAge(const EmeaReinsurancePerilInput& in) const;
    double rateExcess(const EmeaReinsurancePerilInput& in) const;
    double rateDiscountForPeril(const EmeaReinsurancePerilInput& in) const;
    double rateReserveForTerm(const EmeaReinsurancePerilInput& in) const;
    double rateReserveByRoute(const EmeaReinsurancePerilInput& in) const;
    double rateLevyForTerm(const EmeaReinsurancePerilInput& in) const;
    double rateSurchargeByRoute(const EmeaReinsurancePerilInput& in) const;
    double rateLoadingForTerm(const EmeaReinsurancePerilInput& in) const;
    std::vector<std::string> validate(const EmeaReinsurancePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
