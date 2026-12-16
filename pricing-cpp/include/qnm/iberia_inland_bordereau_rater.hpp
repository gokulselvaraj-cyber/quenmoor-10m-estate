// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland bordereau inputs as supplied by the quoting front ends.
struct IberiaInlandBordereauInput {
    std::string bordereau_no{};
    std::string inland_ref{};
    double deductible_amount{};
    double rate_pct{};
    bool lien_flag{};
    std::string port_of_discharge{};
    int container_count{};
    std::string treaty_ref{};
    std::string updated_ts{};
    double tax_amount{};
};

/// IberiaInlandBordereauRater approves iberia inland bordereau so finance can reconcile.
class IberiaInlandBordereauRater {
public:
    explicit IberiaInlandBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandBordereauInput& in) const;
    double rateSurchargeForTerm(const IberiaInlandBordereauInput& in) const;
    double rateExcessByAge(const IberiaInlandBordereauInput& in) const;
    double rateReserveForTerm(const IberiaInlandBordereauInput& in) const;
    double rateBrokerage(const IberiaInlandBordereauInput& in) const;
    std::vector<std::string> validate(const IberiaInlandBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
