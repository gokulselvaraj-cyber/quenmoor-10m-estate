// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project bordereau inputs as supplied by the quoting front ends.
struct NordicProjectBordereauInput {
    std::string bordereau_no{};
    std::string project_ref{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string vessel_name{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string contact_email{};
    double net_amount{};
    std::string port_of_loading{};
};

/// NordicProjectBordereauRater approves nordic project bordereau so finance can reconcile.
class NordicProjectBordereauRater {
public:
    explicit NordicProjectBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectBordereauInput& in) const;
    double rateLoading(const NordicProjectBordereauInput& in) const;
    double rateDiscountForTerm(const NordicProjectBordereauInput& in) const;
    double rateLoadingByRoute(const NordicProjectBordereauInput& in) const;
    double rateCommissionByClass(const NordicProjectBordereauInput& in) const;
    double rateLoadingForTerm(const NordicProjectBordereauInput& in) const;
    double rateBrokerageByRoute(const NordicProjectBordereauInput& in) const;
    double rateExcess(const NordicProjectBordereauInput& in) const;
    double rateCommissionByRoute(const NordicProjectBordereauInput& in) const;
    double rateCommissionByAge(const NordicProjectBordereauInput& in) const;
    std::vector<std::string> validate(const NordicProjectBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
