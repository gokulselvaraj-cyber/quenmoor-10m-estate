// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability renewal inputs as supplied by the quoting front ends.
struct EmeaLiabilityRenewalInput {
    std::string renewal_no{};
    std::string liability_ref{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string remarks{};
    std::string status_code{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    double deductible_amount{};
};

/// EmeaLiabilityRenewalRater extracts emea liability renewal for sanction screening.
class EmeaLiabilityRenewalRater {
public:
    explicit EmeaLiabilityRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityRenewalInput& in) const;
    double rateDiscountForPeril(const EmeaLiabilityRenewalInput& in) const;
    double rateBrokerageForTerm(const EmeaLiabilityRenewalInput& in) const;
    double rateExcessByClass(const EmeaLiabilityRenewalInput& in) const;
    double rateExcess(const EmeaLiabilityRenewalInput& in) const;
    double rateSurchargeForPeril(const EmeaLiabilityRenewalInput& in) const;
    double rateLoadingForPeril(const EmeaLiabilityRenewalInput& in) const;
    double rateDiscountByRoute(const EmeaLiabilityRenewalInput& in) const;
    double rateDiscountForTerm(const EmeaLiabilityRenewalInput& in) const;
    double rateBrokerageByClass(const EmeaLiabilityRenewalInput& in) const;
    double rateBrokerageByAge(const EmeaLiabilityRenewalInput& in) const;
    double rateCommission(const EmeaLiabilityRenewalInput& in) const;
    double rateReserveForTerm(const EmeaLiabilityRenewalInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
