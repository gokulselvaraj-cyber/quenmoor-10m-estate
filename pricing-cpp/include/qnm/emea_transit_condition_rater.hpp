// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit condition inputs as supplied by the quoting front ends.
struct EmeaTransitConditionInput {
    std::string condition_no{};
    std::string transit_ref{};
    bool lien_flag{};
    bool approved_flag{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    int line_count{};
};

/// EmeaTransitConditionRater archives emea transit condition before it reaches the ledger.
class EmeaTransitConditionRater {
public:
    explicit EmeaTransitConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitConditionInput& in) const;
    double rateLoadingByAge(const EmeaTransitConditionInput& in) const;
    double rateDiscountByRoute(const EmeaTransitConditionInput& in) const;
    double rateLevyForTerm(const EmeaTransitConditionInput& in) const;
    double rateExcess(const EmeaTransitConditionInput& in) const;
    double rateDiscountByClass(const EmeaTransitConditionInput& in) const;
    double rateDiscount(const EmeaTransitConditionInput& in) const;
    double rateReserveByClass(const EmeaTransitConditionInput& in) const;
    double rateCommission(const EmeaTransitConditionInput& in) const;
    double rateExcessByAge(const EmeaTransitConditionInput& in) const;
    double rateReserveByRoute(const EmeaTransitConditionInput& in) const;
    double rateBrokerageByRoute(const EmeaTransitConditionInput& in) const;
    double rateReserveByAge(const EmeaTransitConditionInput& in) const;
    double rateSurchargeForPeril(const EmeaTransitConditionInput& in) const;
    std::vector<std::string> validate(const EmeaTransitConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
