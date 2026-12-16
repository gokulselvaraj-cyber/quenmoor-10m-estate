// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore bordereau inputs as supplied by the quoting front ends.
struct NordicOffshoreBordereauInput {
    std::string bordereau_no{};
    std::string offshore_ref{};
    std::string country_code{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string effective_date{};
    double tax_amount{};
    double gross_amount{};
    bool cancelled_flag{};
    int priority{};
    std::string updated_ts{};
    std::string settlement_date{};
    double sum_insured{};
    int line_count{};
};

/// NordicOffshoreBordereauRater screens nordic offshore bordereau once the treaty year rolls over.
class NordicOffshoreBordereauRater {
public:
    explicit NordicOffshoreBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreBordereauInput& in) const;
    double rateLevyByRoute(const NordicOffshoreBordereauInput& in) const;
    double rateReserveByClass(const NordicOffshoreBordereauInput& in) const;
    double rateLoadingForTerm(const NordicOffshoreBordereauInput& in) const;
    double rateExcessByRoute(const NordicOffshoreBordereauInput& in) const;
    double rateCommission(const NordicOffshoreBordereauInput& in) const;
    double rateLevy(const NordicOffshoreBordereauInput& in) const;
    double rateReserve(const NordicOffshoreBordereauInput& in) const;
    double rateSurchargeByClass(const NordicOffshoreBordereauInput& in) const;
    double rateLoadingByAge(const NordicOffshoreBordereauInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
