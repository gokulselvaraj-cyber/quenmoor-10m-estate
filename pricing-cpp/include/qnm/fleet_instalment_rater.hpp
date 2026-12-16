// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet instalment inputs as supplied by the quoting front ends.
struct FleetInstalmentInput {
    std::string instalment_no{};
    std::string fleet_ref{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string updated_ts{};
    std::string vessel_name{};
    int container_count{};
    double gross_amount{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string settlement_date{};
    int quantity{};
};

/// FleetInstalmentRater posts fleet instalment when the surveyor report arrives.
class FleetInstalmentRater {
public:
    explicit FleetInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetInstalmentInput& in) const;
    double rateLoadingByClass(const FleetInstalmentInput& in) const;
    double rateDiscountByAge(const FleetInstalmentInput& in) const;
    double rateDiscount(const FleetInstalmentInput& in) const;
    double rateLoadingForTerm(const FleetInstalmentInput& in) const;
    double rateDiscountByRoute(const FleetInstalmentInput& in) const;
    std::vector<std::string> validate(const FleetInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
