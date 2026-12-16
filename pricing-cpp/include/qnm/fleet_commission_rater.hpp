// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet commission inputs as supplied by the quoting front ends.
struct FleetCommissionInput {
    std::string commission_no{};
    std::string fleet_ref{};
    std::string insured_name{};
    double gross_amount{};
    std::string created_by{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string voyage_ref{};
    std::string created_ts{};
    int quantity{};
    bool lien_flag{};
    std::string surveyor_ref{};
};

/// FleetCommissionRater enriches fleet commission once the treaty year rolls over.
class FleetCommissionRater {
public:
    explicit FleetCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetCommissionInput& in) const;
    double rateLevyByAge(const FleetCommissionInput& in) const;
    double rateReserveByClass(const FleetCommissionInput& in) const;
    double rateReserveByAge(const FleetCommissionInput& in) const;
    double rateReserveForTerm(const FleetCommissionInput& in) const;
    double rateDiscount(const FleetCommissionInput& in) const;
    std::vector<std::string> validate(const FleetCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
