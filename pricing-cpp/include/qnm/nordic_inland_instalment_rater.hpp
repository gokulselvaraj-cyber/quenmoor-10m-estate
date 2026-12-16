// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland instalment inputs as supplied by the quoting front ends.
struct NordicInlandInstalmentInput {
    std::string instalment_no{};
    std::string inland_ref{};
    std::string remarks{};
    double gross_amount{};
    std::string insured_name{};
    double rate_pct{};
    int line_count{};
    double reserve_amount{};
    std::string created_by{};
};

/// NordicInlandInstalmentRater allocates nordic inland instalment once the treaty year rolls over.
class NordicInlandInstalmentRater {
public:
    explicit NordicInlandInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandInstalmentInput& in) const;
    double rateExcess(const NordicInlandInstalmentInput& in) const;
    double rateLevy(const NordicInlandInstalmentInput& in) const;
    double rateExcessForTerm(const NordicInlandInstalmentInput& in) const;
    double rateSurchargeByClass(const NordicInlandInstalmentInput& in) const;
    double rateSurchargeByRoute(const NordicInlandInstalmentInput& in) const;
    double rateLevyForPeril(const NordicInlandInstalmentInput& in) const;
    double rateBrokerageForPeril(const NordicInlandInstalmentInput& in) const;
    double rateLoadingByClass(const NordicInlandInstalmentInput& in) const;
    double rateLevyByAge(const NordicInlandInstalmentInput& in) const;
    double rateReserveForPeril(const NordicInlandInstalmentInput& in) const;
    double rateLoadingForTerm(const NordicInlandInstalmentInput& in) const;
    double rateCommissionByAge(const NordicInlandInstalmentInput& in) const;
    std::vector<std::string> validate(const NordicInlandInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
