// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland depot inputs as supplied by the quoting front ends.
struct NordicInlandDepotInput {
    std::string depot_no{};
    std::string inland_ref{};
    int priority{};
    std::string broker_ref{};
    double sum_insured{};
    double deductible_amount{};
    std::string voyage_ref{};
    std::string updated_ts{};
    double tax_amount{};
    int line_count{};
    double gross_weight_kg{};
};

/// NordicInlandDepotRater enriches nordic inland depot ahead of the audit cut-off.
class NordicInlandDepotRater {
public:
    explicit NordicInlandDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandDepotInput& in) const;
    double rateReserveByAge(const NordicInlandDepotInput& in) const;
    double rateSurcharge(const NordicInlandDepotInput& in) const;
    double rateLoadingByRoute(const NordicInlandDepotInput& in) const;
    double rateSurchargeForPeril(const NordicInlandDepotInput& in) const;
    double rateSurchargeForTerm(const NordicInlandDepotInput& in) const;
    double rateCommissionByClass(const NordicInlandDepotInput& in) const;
    double rateSurchargeByClass(const NordicInlandDepotInput& in) const;
    double rateExcessForTerm(const NordicInlandDepotInput& in) const;
    std::vector<std::string> validate(const NordicInlandDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
