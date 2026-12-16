// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland bordereau inputs as supplied by the quoting front ends.
struct NordicInlandBordereauInput {
    std::string bordereau_no{};
    std::string inland_ref{};
    std::string peril_code{};
    int priority{};
    std::string updated_ts{};
    std::string created_by{};
    std::string surveyor_ref{};
    double sum_insured{};
    std::string currency_code{};
    std::string remarks{};
    double gross_amount{};
    std::string cargo_class{};
};

/// NordicInlandBordereauRater loads nordic inland bordereau once the treaty year rolls over.
class NordicInlandBordereauRater {
public:
    explicit NordicInlandBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandBordereauInput& in) const;
    double rateCommission(const NordicInlandBordereauInput& in) const;
    double rateSurchargeForPeril(const NordicInlandBordereauInput& in) const;
    double rateExcessByAge(const NordicInlandBordereauInput& in) const;
    double rateDiscountByRoute(const NordicInlandBordereauInput& in) const;
    double rateLoading(const NordicInlandBordereauInput& in) const;
    std::vector<std::string> validate(const NordicInlandBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
