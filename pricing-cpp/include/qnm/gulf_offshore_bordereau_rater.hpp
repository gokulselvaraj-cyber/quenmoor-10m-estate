// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore bordereau inputs as supplied by the quoting front ends.
struct GulfOffshoreBordereauInput {
    std::string bordereau_no{};
    std::string offshore_ref{};
    double sum_insured{};
    std::string broker_ref{};
    int line_count{};
    std::string insured_name{};
    std::string created_by{};
    double net_amount{};
    double tax_amount{};
    std::string country_code{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string cargo_class{};
};

/// GulfOffshoreBordereauRater posts gulf offshore bordereau for the claims handler queue.
class GulfOffshoreBordereauRater {
public:
    explicit GulfOffshoreBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreBordereauInput& in) const;
    double rateDiscountByAge(const GulfOffshoreBordereauInput& in) const;
    double rateLoadingForPeril(const GulfOffshoreBordereauInput& in) const;
    double rateDiscountByRoute(const GulfOffshoreBordereauInput& in) const;
    double rateExcess(const GulfOffshoreBordereauInput& in) const;
    double rateCommissionByRoute(const GulfOffshoreBordereauInput& in) const;
    double rateCommissionForTerm(const GulfOffshoreBordereauInput& in) const;
    double rateLoadingByAge(const GulfOffshoreBordereauInput& in) const;
    double rateLoadingForTerm(const GulfOffshoreBordereauInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
