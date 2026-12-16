// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance exclusion inputs as supplied by the quoting front ends.
struct EmeaReinsuranceExclusionInput {
    std::string exclusion_no{};
    std::string reinsurance_ref{};
    std::string voyage_ref{};
    std::string created_ts{};
    double deductible_amount{};
    std::string vessel_name{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string country_code{};
    std::string cargo_class{};
    int quantity{};
};

/// EmeaReinsuranceExclusionRater allocates emea reinsurance exclusion for the nightly close.
class EmeaReinsuranceExclusionRater {
public:
    explicit EmeaReinsuranceExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceExclusionInput& in) const;
    double rateBrokerageByClass(const EmeaReinsuranceExclusionInput& in) const;
    double rateDiscountByRoute(const EmeaReinsuranceExclusionInput& in) const;
    double rateDiscountForPeril(const EmeaReinsuranceExclusionInput& in) const;
    double rateReserveForPeril(const EmeaReinsuranceExclusionInput& in) const;
    double rateDiscount(const EmeaReinsuranceExclusionInput& in) const;
    double rateLevyByRoute(const EmeaReinsuranceExclusionInput& in) const;
    double rateCommission(const EmeaReinsuranceExclusionInput& in) const;
    double rateCommissionForPeril(const EmeaReinsuranceExclusionInput& in) const;
    double rateLevyForPeril(const EmeaReinsuranceExclusionInput& in) const;
    double rateSurcharge(const EmeaReinsuranceExclusionInput& in) const;
    double rateSurchargeByRoute(const EmeaReinsuranceExclusionInput& in) const;
    double rateLoadingForTerm(const EmeaReinsuranceExclusionInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
