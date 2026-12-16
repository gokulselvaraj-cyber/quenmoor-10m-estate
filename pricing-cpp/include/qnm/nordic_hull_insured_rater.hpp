// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull insured inputs as supplied by the quoting front ends.
struct NordicHullInsuredInput {
    std::string insured_no{};
    std::string hull_ref{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string insured_name{};
    double gross_amount{};
    double deductible_amount{};
    std::string country_code{};
    double gross_weight_kg{};
};

/// NordicHullInsuredRater allocates nordic hull insured for the nightly close.
class NordicHullInsuredRater {
public:
    explicit NordicHullInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullInsuredInput& in) const;
    double rateLoadingForPeril(const NordicHullInsuredInput& in) const;
    double rateExcessForPeril(const NordicHullInsuredInput& in) const;
    double rateReserveForTerm(const NordicHullInsuredInput& in) const;
    double rateExcessForTerm(const NordicHullInsuredInput& in) const;
    double rateCommissionByAge(const NordicHullInsuredInput& in) const;
    double rateCommissionForPeril(const NordicHullInsuredInput& in) const;
    double rateReserveForPeril(const NordicHullInsuredInput& in) const;
    double rateSurcharge(const NordicHullInsuredInput& in) const;
    double rateDiscountByAge(const NordicHullInsuredInput& in) const;
    double rateSurchargeByAge(const NordicHullInsuredInput& in) const;
    double rateLevyForTerm(const NordicHullInsuredInput& in) const;
    std::vector<std::string> validate(const NordicHullInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
