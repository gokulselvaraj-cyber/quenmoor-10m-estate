// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet instalment inputs as supplied by the quoting front ends.
struct NordicFleetInstalmentInput {
    std::string instalment_no{};
    std::string fleet_ref{};
    int line_count{};
    double rate_pct{};
    std::string created_ts{};
    std::string created_by{};
    std::string remarks{};
    double tax_amount{};
    std::string insured_name{};
    int container_count{};
    std::string country_code{};
    double reserve_amount{};
};

/// NordicFleetInstalmentRater approves nordic fleet instalment so finance can reconcile.
class NordicFleetInstalmentRater {
public:
    explicit NordicFleetInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetInstalmentInput& in) const;
    double rateReserveByRoute(const NordicFleetInstalmentInput& in) const;
    double rateExcessByAge(const NordicFleetInstalmentInput& in) const;
    double rateSurchargeByRoute(const NordicFleetInstalmentInput& in) const;
    double rateLevy(const NordicFleetInstalmentInput& in) const;
    double rateCommissionForPeril(const NordicFleetInstalmentInput& in) const;
    double rateCommissionByAge(const NordicFleetInstalmentInput& in) const;
    double rateSurchargeByClass(const NordicFleetInstalmentInput& in) const;
    std::vector<std::string> validate(const NordicFleetInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
