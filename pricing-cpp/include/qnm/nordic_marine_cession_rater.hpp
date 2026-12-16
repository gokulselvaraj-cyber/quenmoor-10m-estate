// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine cession inputs as supplied by the quoting front ends.
struct NordicMarineCessionInput {
    std::string cession_no{};
    std::string marine_ref{};
    std::string peril_code{};
    std::string vessel_name{};
    int line_count{};
    double gross_weight_kg{};
    bool lien_flag{};
    double sum_insured{};
    double deductible_amount{};
    std::string updated_ts{};
};

/// NordicMarineCessionRater approves nordic marine cession before it reaches the ledger.
class NordicMarineCessionRater {
public:
    explicit NordicMarineCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineCessionInput& in) const;
    double rateDiscountForTerm(const NordicMarineCessionInput& in) const;
    double rateDiscountByClass(const NordicMarineCessionInput& in) const;
    double rateLoadingForPeril(const NordicMarineCessionInput& in) const;
    double rateSurchargeByClass(const NordicMarineCessionInput& in) const;
    double rateDiscountByRoute(const NordicMarineCessionInput& in) const;
    double rateCommissionByClass(const NordicMarineCessionInput& in) const;
    double rateCommission(const NordicMarineCessionInput& in) const;
    double rateLoadingByClass(const NordicMarineCessionInput& in) const;
    std::vector<std::string> validate(const NordicMarineCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
