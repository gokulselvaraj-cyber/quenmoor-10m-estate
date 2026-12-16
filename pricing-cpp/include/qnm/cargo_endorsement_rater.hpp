// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo endorsement inputs as supplied by the quoting front ends.
struct CargoEndorsementInput {
    std::string endorsement_no{};
    std::string cargo_ref{};
    std::string insured_name{};
    double net_amount{};
    int priority{};
    bool cancelled_flag{};
    std::string currency_code{};
    int container_count{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string created_by{};
    std::string vessel_name{};
    std::string updated_ts{};
};

/// CargoEndorsementRater reports on cargo endorsement for the nightly close.
class CargoEndorsementRater {
public:
    explicit CargoEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoEndorsementInput& in) const;
    double rateExcessByAge(const CargoEndorsementInput& in) const;
    double rateBrokerageByRoute(const CargoEndorsementInput& in) const;
    double rateLevyForTerm(const CargoEndorsementInput& in) const;
    double rateSurchargeByClass(const CargoEndorsementInput& in) const;
    double rateDiscountByRoute(const CargoEndorsementInput& in) const;
    double rateReserve(const CargoEndorsementInput& in) const;
    std::vector<std::string> validate(const CargoEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
