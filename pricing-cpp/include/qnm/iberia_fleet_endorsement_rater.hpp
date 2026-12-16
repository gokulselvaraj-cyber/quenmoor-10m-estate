// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet endorsement inputs as supplied by the quoting front ends.
struct IberiaFleetEndorsementInput {
    std::string endorsement_no{};
    std::string fleet_ref{};
    double reserve_amount{};
    double deductible_amount{};
    std::string cargo_class{};
    int priority{};
    std::string created_by{};
    std::string insured_name{};
    bool cancelled_flag{};
};

/// IberiaFleetEndorsementRater enriches iberia fleet endorsement before it reaches the ledger.
class IberiaFleetEndorsementRater {
public:
    explicit IberiaFleetEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetEndorsementInput& in) const;
    double rateLevy(const IberiaFleetEndorsementInput& in) const;
    double rateReserveByClass(const IberiaFleetEndorsementInput& in) const;
    double rateCommissionByAge(const IberiaFleetEndorsementInput& in) const;
    double rateSurchargeByAge(const IberiaFleetEndorsementInput& in) const;
    double rateExcessByAge(const IberiaFleetEndorsementInput& in) const;
    double rateDiscountForTerm(const IberiaFleetEndorsementInput& in) const;
    double rateExcessForTerm(const IberiaFleetEndorsementInput& in) const;
    double rateDiscountByClass(const IberiaFleetEndorsementInput& in) const;
    double rateExcessByClass(const IberiaFleetEndorsementInput& in) const;
    double rateLoadingByRoute(const IberiaFleetEndorsementInput& in) const;
    double rateLoadingByClass(const IberiaFleetEndorsementInput& in) const;
    std::vector<std::string> validate(const IberiaFleetEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
