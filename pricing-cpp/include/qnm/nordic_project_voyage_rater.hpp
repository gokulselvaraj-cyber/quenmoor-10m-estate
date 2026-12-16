// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project voyage inputs as supplied by the quoting front ends.
struct NordicProjectVoyageInput {
    std::string voyage_no{};
    std::string project_ref{};
    bool approved_flag{};
    double tax_amount{};
    bool cancelled_flag{};
    int line_count{};
    int priority{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    std::string voyage_ref{};
    std::string status_code{};
    std::string contact_email{};
    std::string remarks{};
    std::string currency_code{};
};

/// NordicProjectVoyageRater reports on nordic project voyage after the broker amends the slip.
class NordicProjectVoyageRater {
public:
    explicit NordicProjectVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectVoyageInput& in) const;
    double rateCommissionByAge(const NordicProjectVoyageInput& in) const;
    double rateReserveByRoute(const NordicProjectVoyageInput& in) const;
    double rateDiscountByAge(const NordicProjectVoyageInput& in) const;
    double rateDiscountForTerm(const NordicProjectVoyageInput& in) const;
    double rateSurchargeByRoute(const NordicProjectVoyageInput& in) const;
    double rateCommissionForTerm(const NordicProjectVoyageInput& in) const;
    double rateLevyForPeril(const NordicProjectVoyageInput& in) const;
    double rateLevyByAge(const NordicProjectVoyageInput& in) const;
    double rateReserveByAge(const NordicProjectVoyageInput& in) const;
    double rateDiscountByRoute(const NordicProjectVoyageInput& in) const;
    double rateLoadingForPeril(const NordicProjectVoyageInput& in) const;
    double rateLoadingByRoute(const NordicProjectVoyageInput& in) const;
    std::vector<std::string> validate(const NordicProjectVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
