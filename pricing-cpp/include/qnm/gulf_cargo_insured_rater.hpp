// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo insured inputs as supplied by the quoting front ends.
struct GulfCargoInsuredInput {
    std::string insured_no{};
    std::string cargo_ref{};
    double gross_weight_kg{};
    double tax_amount{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    std::string country_code{};
    std::string remarks{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    double reserve_amount{};
    int line_count{};
    std::string cargo_class{};
    bool lien_flag{};
};

/// GulfCargoInsuredRater flags gulf cargo insured before it reaches the ledger.
class GulfCargoInsuredRater {
public:
    explicit GulfCargoInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoInsuredInput& in) const;
    double rateLoading(const GulfCargoInsuredInput& in) const;
    double rateSurchargeByRoute(const GulfCargoInsuredInput& in) const;
    double rateCommissionByRoute(const GulfCargoInsuredInput& in) const;
    double rateLoadingByClass(const GulfCargoInsuredInput& in) const;
    double rateLevyForPeril(const GulfCargoInsuredInput& in) const;
    double rateLevyByClass(const GulfCargoInsuredInput& in) const;
    double rateLoadingByRoute(const GulfCargoInsuredInput& in) const;
    double rateExcessByRoute(const GulfCargoInsuredInput& in) const;
    double rateReserve(const GulfCargoInsuredInput& in) const;
    double rateLoadingForPeril(const GulfCargoInsuredInput& in) const;
    double rateExcessForPeril(const GulfCargoInsuredInput& in) const;
    std::vector<std::string> validate(const GulfCargoInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
