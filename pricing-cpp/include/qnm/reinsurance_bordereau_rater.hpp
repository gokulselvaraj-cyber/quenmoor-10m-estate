// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance bordereau inputs as supplied by the quoting front ends.
struct ReinsuranceBordereauInput {
    std::string bordereau_no{};
    std::string reinsurance_ref{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    std::string insured_name{};
    double deductible_amount{};
    double tax_amount{};
    double gross_amount{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string status_code{};
};

/// ReinsuranceBordereauRater flags reinsurance bordereau after the broker amends the slip.
class ReinsuranceBordereauRater {
public:
    explicit ReinsuranceBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceBordereauInput& in) const;
    double rateBrokerageForPeril(const ReinsuranceBordereauInput& in) const;
    double rateLoadingByClass(const ReinsuranceBordereauInput& in) const;
    double rateSurcharge(const ReinsuranceBordereauInput& in) const;
    double rateSurchargeByClass(const ReinsuranceBordereauInput& in) const;
    double rateExcess(const ReinsuranceBordereauInput& in) const;
    double rateReserve(const ReinsuranceBordereauInput& in) const;
    double rateDiscountByAge(const ReinsuranceBordereauInput& in) const;
    double rateExcessForPeril(const ReinsuranceBordereauInput& in) const;
    double rateDiscount(const ReinsuranceBordereauInput& in) const;
    double rateLevy(const ReinsuranceBordereauInput& in) const;
    double rateLevyByRoute(const ReinsuranceBordereauInput& in) const;
    double rateDiscountByClass(const ReinsuranceBordereauInput& in) const;
    std::vector<std::string> validate(const ReinsuranceBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
