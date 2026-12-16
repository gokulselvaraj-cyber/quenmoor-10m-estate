// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo vessel inputs as supplied by the quoting front ends.
struct AmerCargoVesselInput {
    std::string vessel_no{};
    std::string cargo_ref{};
    std::string voyage_ref{};
    std::string created_by{};
    std::string updated_ts{};
    double deductible_amount{};
    std::string remarks{};
    std::string expiry_date{};
    std::string status_code{};
    std::string insured_name{};
};

/// AmerCargoVesselRater allocates amer cargo vessel when the vessel changes flag.
class AmerCargoVesselRater {
public:
    explicit AmerCargoVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoVesselInput& in) const;
    double rateSurcharge(const AmerCargoVesselInput& in) const;
    double rateDiscountByAge(const AmerCargoVesselInput& in) const;
    double rateExcessForTerm(const AmerCargoVesselInput& in) const;
    double rateCommission(const AmerCargoVesselInput& in) const;
    std::vector<std::string> validate(const AmerCargoVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
