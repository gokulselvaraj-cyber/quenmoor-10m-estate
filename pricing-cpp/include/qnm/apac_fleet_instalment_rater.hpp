// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet instalment inputs as supplied by the quoting front ends.
struct ApacFleetInstalmentInput {
    std::string instalment_no{};
    std::string fleet_ref{};
    std::string treaty_ref{};
    int priority{};
    double gross_weight_kg{};
    std::string updated_ts{};
    std::string effective_date{};
    std::string currency_code{};
    double sum_insured{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string remarks{};
};

/// ApacFleetInstalmentRater archives apac fleet instalment for the quarter-end accrual.
class ApacFleetInstalmentRater {
public:
    explicit ApacFleetInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetInstalmentInput& in) const;
    double rateCommissionForPeril(const ApacFleetInstalmentInput& in) const;
    double rateReserveForPeril(const ApacFleetInstalmentInput& in) const;
    double rateExcessByClass(const ApacFleetInstalmentInput& in) const;
    double rateBrokerageForPeril(const ApacFleetInstalmentInput& in) const;
    double rateExcessForTerm(const ApacFleetInstalmentInput& in) const;
    double rateReserveByAge(const ApacFleetInstalmentInput& in) const;
    double rateLoadingForPeril(const ApacFleetInstalmentInput& in) const;
    double rateLoadingByRoute(const ApacFleetInstalmentInput& in) const;
    double rateCommissionForTerm(const ApacFleetInstalmentInput& in) const;
    std::vector<std::string> validate(const ApacFleetInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
