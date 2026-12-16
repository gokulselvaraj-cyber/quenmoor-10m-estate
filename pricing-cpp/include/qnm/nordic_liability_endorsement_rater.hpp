// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability endorsement inputs as supplied by the quoting front ends.
struct NordicLiabilityEndorsementInput {
    std::string endorsement_no{};
    std::string liability_ref{};
    int container_count{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string country_code{};
    std::string insured_name{};
    int quantity{};
    std::string created_by{};
    std::string status_code{};
    double deductible_amount{};
};

/// NordicLiabilityEndorsementRater flags nordic liability endorsement before it reaches the ledger.
class NordicLiabilityEndorsementRater {
public:
    explicit NordicLiabilityEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityEndorsementInput& in) const;
    double rateLoadingByClass(const NordicLiabilityEndorsementInput& in) const;
    double rateReserveByAge(const NordicLiabilityEndorsementInput& in) const;
    double rateSurchargeByClass(const NordicLiabilityEndorsementInput& in) const;
    double rateCommissionForTerm(const NordicLiabilityEndorsementInput& in) const;
    double rateLoadingByAge(const NordicLiabilityEndorsementInput& in) const;
    double rateLevyByRoute(const NordicLiabilityEndorsementInput& in) const;
    double rateSurchargeByRoute(const NordicLiabilityEndorsementInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
