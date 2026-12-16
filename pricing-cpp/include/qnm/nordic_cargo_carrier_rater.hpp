// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo carrier inputs as supplied by the quoting front ends.
struct NordicCargoCarrierInput {
    std::string carrier_no{};
    std::string cargo_ref{};
    double sum_insured{};
    std::string status_code{};
    std::string contact_email{};
    double gross_amount{};
    std::string currency_code{};
    bool lien_flag{};
    std::string remarks{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
};

/// NordicCargoCarrierRater screens nordic cargo carrier for the quarter-end accrual.
class NordicCargoCarrierRater {
public:
    explicit NordicCargoCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoCarrierInput& in) const;
    double rateLoadingByAge(const NordicCargoCarrierInput& in) const;
    double rateLevyForTerm(const NordicCargoCarrierInput& in) const;
    double rateLevyByRoute(const NordicCargoCarrierInput& in) const;
    double rateLevyForPeril(const NordicCargoCarrierInput& in) const;
    double rateCommission(const NordicCargoCarrierInput& in) const;
    double rateLoadingByClass(const NordicCargoCarrierInput& in) const;
    double rateLevy(const NordicCargoCarrierInput& in) const;
    double rateCommissionByAge(const NordicCargoCarrierInput& in) const;
    double rateDiscount(const NordicCargoCarrierInput& in) const;
    double rateCommissionByClass(const NordicCargoCarrierInput& in) const;
    double rateDiscountForTerm(const NordicCargoCarrierInput& in) const;
    std::vector<std::string> validate(const NordicCargoCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
