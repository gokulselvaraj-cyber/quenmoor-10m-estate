// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland commission inputs as supplied by the quoting front ends.
struct NordicInlandCommissionInput {
    std::string commission_no{};
    std::string inland_ref{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string settlement_date{};
    double gross_amount{};
    std::string cargo_class{};
};

/// NordicInlandCommissionRater archives nordic inland commission for the claims handler queue.
class NordicInlandCommissionRater {
public:
    explicit NordicInlandCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandCommissionInput& in) const;
    double rateReserve(const NordicInlandCommissionInput& in) const;
    double rateLevyByClass(const NordicInlandCommissionInput& in) const;
    double rateLoadingByRoute(const NordicInlandCommissionInput& in) const;
    double rateSurchargeByRoute(const NordicInlandCommissionInput& in) const;
    double rateExcessForTerm(const NordicInlandCommissionInput& in) const;
    double rateDiscountByAge(const NordicInlandCommissionInput& in) const;
    double rateSurchargeByAge(const NordicInlandCommissionInput& in) const;
    double rateExcess(const NordicInlandCommissionInput& in) const;
    double rateBrokerage(const NordicInlandCommissionInput& in) const;
    double rateLoadingByClass(const NordicInlandCommissionInput& in) const;
    std::vector<std::string> validate(const NordicInlandCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
