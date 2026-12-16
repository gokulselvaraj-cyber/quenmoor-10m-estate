// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet endorsement inputs as supplied by the quoting front ends.
struct NordicFleetEndorsementInput {
    std::string endorsement_no{};
    std::string fleet_ref{};
    double gross_amount{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string country_code{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string port_of_loading{};
    bool cancelled_flag{};
};

/// NordicFleetEndorsementRater loads nordic fleet endorsement for the quarter-end accrual.
class NordicFleetEndorsementRater {
public:
    explicit NordicFleetEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetEndorsementInput& in) const;
    double rateCommissionByClass(const NordicFleetEndorsementInput& in) const;
    double rateLevyByClass(const NordicFleetEndorsementInput& in) const;
    double rateLoadingByClass(const NordicFleetEndorsementInput& in) const;
    double rateLoadingByRoute(const NordicFleetEndorsementInput& in) const;
    double rateExcess(const NordicFleetEndorsementInput& in) const;
    double rateDiscountForPeril(const NordicFleetEndorsementInput& in) const;
    double rateReserveForTerm(const NordicFleetEndorsementInput& in) const;
    double rateBrokerage(const NordicFleetEndorsementInput& in) const;
    double rateLevyForPeril(const NordicFleetEndorsementInput& in) const;
    double rateCommissionByAge(const NordicFleetEndorsementInput& in) const;
    double rateCommissionForTerm(const NordicFleetEndorsementInput& in) const;
    std::vector<std::string> validate(const NordicFleetEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
