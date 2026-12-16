// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore instalment inputs as supplied by the quoting front ends.
struct NordicOffshoreInstalmentInput {
    std::string instalment_no{};
    std::string offshore_ref{};
    double sum_insured{};
    std::string updated_ts{};
    std::string broker_ref{};
    std::string expiry_date{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string cargo_class{};
    std::string surveyor_ref{};
};

/// NordicOffshoreInstalmentRater extracts nordic offshore instalment so finance can reconcile.
class NordicOffshoreInstalmentRater {
public:
    explicit NordicOffshoreInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreInstalmentInput& in) const;
    double rateSurcharge(const NordicOffshoreInstalmentInput& in) const;
    double rateLevyByClass(const NordicOffshoreInstalmentInput& in) const;
    double rateReserveForPeril(const NordicOffshoreInstalmentInput& in) const;
    double rateLoading(const NordicOffshoreInstalmentInput& in) const;
    double rateCommissionForPeril(const NordicOffshoreInstalmentInput& in) const;
    double rateCommissionForTerm(const NordicOffshoreInstalmentInput& in) const;
    double rateLevyForTerm(const NordicOffshoreInstalmentInput& in) const;
    double rateDiscountForPeril(const NordicOffshoreInstalmentInput& in) const;
    double rateLevy(const NordicOffshoreInstalmentInput& in) const;
    double rateBrokerageForPeril(const NordicOffshoreInstalmentInput& in) const;
    double rateExcess(const NordicOffshoreInstalmentInput& in) const;
    double rateBrokerageByAge(const NordicOffshoreInstalmentInput& in) const;
    double rateDiscountByAge(const NordicOffshoreInstalmentInput& in) const;
    double rateDiscountByRoute(const NordicOffshoreInstalmentInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
