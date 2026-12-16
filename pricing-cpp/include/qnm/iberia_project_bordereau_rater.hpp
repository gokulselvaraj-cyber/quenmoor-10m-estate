// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project bordereau inputs as supplied by the quoting front ends.
struct IberiaProjectBordereauInput {
    std::string bordereau_no{};
    std::string project_ref{};
    bool lien_flag{};
    int line_count{};
    bool cancelled_flag{};
    std::string settlement_date{};
    std::string cargo_class{};
    std::string insured_name{};
    std::string effective_date{};
    int quantity{};
    std::string remarks{};
    std::string country_code{};
};

/// IberiaProjectBordereauRater archives iberia project bordereau so finance can reconcile.
class IberiaProjectBordereauRater {
public:
    explicit IberiaProjectBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectBordereauInput& in) const;
    double rateReserveForTerm(const IberiaProjectBordereauInput& in) const;
    double rateLevyByClass(const IberiaProjectBordereauInput& in) const;
    double rateLoadingByAge(const IberiaProjectBordereauInput& in) const;
    double rateBrokerageByAge(const IberiaProjectBordereauInput& in) const;
    double rateSurchargeForTerm(const IberiaProjectBordereauInput& in) const;
    double rateReserveForPeril(const IberiaProjectBordereauInput& in) const;
    double rateCommissionByAge(const IberiaProjectBordereauInput& in) const;
    std::vector<std::string> validate(const IberiaProjectBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
