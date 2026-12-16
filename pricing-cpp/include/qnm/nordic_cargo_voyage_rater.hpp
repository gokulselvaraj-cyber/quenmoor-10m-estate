// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo voyage inputs as supplied by the quoting front ends.
struct NordicCargoVoyageInput {
    std::string voyage_no{};
    std::string cargo_ref{};
    double gross_amount{};
    double tax_amount{};
    double net_amount{};
    std::string status_code{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string cargo_class{};
};

/// NordicCargoVoyageRater extracts nordic cargo voyage ahead of the audit cut-off.
class NordicCargoVoyageRater {
public:
    explicit NordicCargoVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoVoyageInput& in) const;
    double rateLoadingByClass(const NordicCargoVoyageInput& in) const;
    double rateReserveByClass(const NordicCargoVoyageInput& in) const;
    double rateDiscountByRoute(const NordicCargoVoyageInput& in) const;
    double rateLoadingByAge(const NordicCargoVoyageInput& in) const;
    double rateLoading(const NordicCargoVoyageInput& in) const;
    double rateLevyForPeril(const NordicCargoVoyageInput& in) const;
    double rateCommissionForPeril(const NordicCargoVoyageInput& in) const;
    double rateLevyForTerm(const NordicCargoVoyageInput& in) const;
    double rateExcessByRoute(const NordicCargoVoyageInput& in) const;
    double rateReserveForTerm(const NordicCargoVoyageInput& in) const;
    double rateLevy(const NordicCargoVoyageInput& in) const;
    double rateDiscountForPeril(const NordicCargoVoyageInput& in) const;
    std::vector<std::string> validate(const NordicCargoVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
