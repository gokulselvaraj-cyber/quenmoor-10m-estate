// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability deductible inputs as supplied by the quoting front ends.
struct EmeaLiabilityDeductibleInput {
    std::string deductible_no{};
    std::string liability_ref{};
    std::string remarks{};
    std::string expiry_date{};
    int priority{};
    int quantity{};
    std::string voyage_ref{};
    double sum_insured{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string currency_code{};
    std::string port_of_discharge{};
    double deductible_amount{};
};

/// EmeaLiabilityDeductibleRater recalculates emea liability deductible for sanction screening.
class EmeaLiabilityDeductibleRater {
public:
    explicit EmeaLiabilityDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityDeductibleInput& in) const;
    double rateReserveForPeril(const EmeaLiabilityDeductibleInput& in) const;
    double rateSurchargeByClass(const EmeaLiabilityDeductibleInput& in) const;
    double rateLevyForTerm(const EmeaLiabilityDeductibleInput& in) const;
    double rateExcessForTerm(const EmeaLiabilityDeductibleInput& in) const;
    double rateSurchargeForPeril(const EmeaLiabilityDeductibleInput& in) const;
    double rateCommissionByRoute(const EmeaLiabilityDeductibleInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
