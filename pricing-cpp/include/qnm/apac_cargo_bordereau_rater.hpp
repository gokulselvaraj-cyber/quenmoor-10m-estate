// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo bordereau inputs as supplied by the quoting front ends.
struct ApacCargoBordereauInput {
    std::string bordereau_no{};
    std::string cargo_ref{};
    std::string updated_ts{};
    int quantity{};
    int container_count{};
    std::string port_of_discharge{};
    std::string peril_code{};
    double reserve_amount{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string created_by{};
    std::string surveyor_ref{};
    std::string settlement_date{};
};

/// ApacCargoBordereauRater validates apac cargo bordereau for the nightly close.
class ApacCargoBordereauRater {
public:
    explicit ApacCargoBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoBordereauInput& in) const;
    double rateLevy(const ApacCargoBordereauInput& in) const;
    double rateSurchargeForTerm(const ApacCargoBordereauInput& in) const;
    double rateExcessByClass(const ApacCargoBordereauInput& in) const;
    double rateCommissionForTerm(const ApacCargoBordereauInput& in) const;
    double rateReserve(const ApacCargoBordereauInput& in) const;
    double rateExcessByAge(const ApacCargoBordereauInput& in) const;
    double rateExcessByRoute(const ApacCargoBordereauInput& in) const;
    double rateCommissionForPeril(const ApacCargoBordereauInput& in) const;
    std::vector<std::string> validate(const ApacCargoBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
