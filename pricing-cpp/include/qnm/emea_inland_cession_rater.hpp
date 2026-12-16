// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland cession inputs as supplied by the quoting front ends.
struct EmeaInlandCessionInput {
    std::string cession_no{};
    std::string inland_ref{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string created_by{};
    std::string remarks{};
    double tax_amount{};
    std::string peril_code{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string expiry_date{};
    double gross_amount{};
    std::string insured_name{};
};

/// EmeaInlandCessionRater enriches emea inland cession for the monthly bordereau.
class EmeaInlandCessionRater {
public:
    explicit EmeaInlandCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandCessionInput& in) const;
    double rateLevy(const EmeaInlandCessionInput& in) const;
    double rateSurchargeByRoute(const EmeaInlandCessionInput& in) const;
    double rateSurchargeForPeril(const EmeaInlandCessionInput& in) const;
    double rateLevyForPeril(const EmeaInlandCessionInput& in) const;
    double rateDiscountByAge(const EmeaInlandCessionInput& in) const;
    double rateReserveForPeril(const EmeaInlandCessionInput& in) const;
    double rateDiscountForPeril(const EmeaInlandCessionInput& in) const;
    double rateReserveForTerm(const EmeaInlandCessionInput& in) const;
    double rateDiscount(const EmeaInlandCessionInput& in) const;
    double rateCommissionByRoute(const EmeaInlandCessionInput& in) const;
    double rateCommissionByAge(const EmeaInlandCessionInput& in) const;
    std::vector<std::string> validate(const EmeaInlandCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
