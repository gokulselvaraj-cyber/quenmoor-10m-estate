// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet bordereau inputs as supplied by the quoting front ends.
struct AmerFleetBordereauInput {
    std::string bordereau_no{};
    std::string fleet_ref{};
    std::string vessel_name{};
    std::string cargo_class{};
    int priority{};
    std::string country_code{};
    std::string contact_email{};
    std::string created_by{};
    bool approved_flag{};
};

/// AmerFleetBordereauRater enriches amer fleet bordereau for the nightly close.
class AmerFleetBordereauRater {
public:
    explicit AmerFleetBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetBordereauInput& in) const;
    double rateExcessByRoute(const AmerFleetBordereauInput& in) const;
    double rateSurchargeByClass(const AmerFleetBordereauInput& in) const;
    double rateLoading(const AmerFleetBordereauInput& in) const;
    double rateExcessForTerm(const AmerFleetBordereauInput& in) const;
    double rateReserveByAge(const AmerFleetBordereauInput& in) const;
    std::vector<std::string> validate(const AmerFleetBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
