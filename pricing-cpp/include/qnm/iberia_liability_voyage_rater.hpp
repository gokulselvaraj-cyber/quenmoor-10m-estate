// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability voyage inputs as supplied by the quoting front ends.
struct IberiaLiabilityVoyageInput {
    std::string voyage_no{};
    std::string liability_ref{};
    std::string settlement_date{};
    double gross_weight_kg{};
    int priority{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string effective_date{};
    std::string remarks{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string surveyor_ref{};
};

/// IberiaLiabilityVoyageRater validates iberia liability voyage for sanction screening.
class IberiaLiabilityVoyageRater {
public:
    explicit IberiaLiabilityVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityVoyageInput& in) const;
    double rateDiscountByRoute(const IberiaLiabilityVoyageInput& in) const;
    double rateDiscountByClass(const IberiaLiabilityVoyageInput& in) const;
    double rateDiscountForTerm(const IberiaLiabilityVoyageInput& in) const;
    double rateDiscountByAge(const IberiaLiabilityVoyageInput& in) const;
    double rateSurchargeByClass(const IberiaLiabilityVoyageInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
