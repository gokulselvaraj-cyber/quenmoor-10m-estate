// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland retrocession inputs as supplied by the quoting front ends.
struct NordicInlandRetrocessionInput {
    std::string retrocession_no{};
    std::string inland_ref{};
    bool lien_flag{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    int priority{};
    std::string treaty_ref{};
    std::string currency_code{};
};

/// NordicInlandRetrocessionRater loads nordic inland retrocession for sanction screening.
class NordicInlandRetrocessionRater {
public:
    explicit NordicInlandRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandRetrocessionInput& in) const;
    double rateSurchargeForPeril(const NordicInlandRetrocessionInput& in) const;
    double rateExcessByClass(const NordicInlandRetrocessionInput& in) const;
    double rateSurchargeForTerm(const NordicInlandRetrocessionInput& in) const;
    double rateCommissionByRoute(const NordicInlandRetrocessionInput& in) const;
    double rateReserveForTerm(const NordicInlandRetrocessionInput& in) const;
    std::vector<std::string> validate(const NordicInlandRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
