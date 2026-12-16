// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet instalment inputs as supplied by the quoting front ends.
struct AmerFleetInstalmentInput {
    std::string instalment_no{};
    std::string fleet_ref{};
    int line_count{};
    bool lien_flag{};
    std::string currency_code{};
    std::string peril_code{};
    std::string settlement_date{};
    double sum_insured{};
    std::string created_ts{};
    std::string surveyor_ref{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string port_of_loading{};
};

/// AmerFleetInstalmentRater reverses amer fleet instalment for the claims handler queue.
class AmerFleetInstalmentRater {
public:
    explicit AmerFleetInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetInstalmentInput& in) const;
    double rateExcessForPeril(const AmerFleetInstalmentInput& in) const;
    double rateBrokerage(const AmerFleetInstalmentInput& in) const;
    double rateDiscountByRoute(const AmerFleetInstalmentInput& in) const;
    double rateLoadingByAge(const AmerFleetInstalmentInput& in) const;
    double rateLevy(const AmerFleetInstalmentInput& in) const;
    double rateLevyByRoute(const AmerFleetInstalmentInput& in) const;
    double rateCommissionForTerm(const AmerFleetInstalmentInput& in) const;
    double rateDiscountForPeril(const AmerFleetInstalmentInput& in) const;
    double rateCommission(const AmerFleetInstalmentInput& in) const;
    double rateLoadingForPeril(const AmerFleetInstalmentInput& in) const;
    double rateExcess(const AmerFleetInstalmentInput& in) const;
    std::vector<std::string> validate(const AmerFleetInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
