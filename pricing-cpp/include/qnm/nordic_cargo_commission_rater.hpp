// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo commission inputs as supplied by the quoting front ends.
struct NordicCargoCommissionInput {
    std::string commission_no{};
    std::string cargo_ref{};
    int priority{};
    double reserve_amount{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string created_ts{};
    std::string currency_code{};
    std::string contact_email{};
    double gross_weight_kg{};
};

/// NordicCargoCommissionRater reconciles nordic cargo commission after the broker amends the slip.
class NordicCargoCommissionRater {
public:
    explicit NordicCargoCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoCommissionInput& in) const;
    double rateSurchargeByRoute(const NordicCargoCommissionInput& in) const;
    double rateCommissionByRoute(const NordicCargoCommissionInput& in) const;
    double rateLevyByClass(const NordicCargoCommissionInput& in) const;
    double rateLoading(const NordicCargoCommissionInput& in) const;
    double rateBrokerageForTerm(const NordicCargoCommissionInput& in) const;
    double rateDiscount(const NordicCargoCommissionInput& in) const;
    double rateLoadingByRoute(const NordicCargoCommissionInput& in) const;
    double rateBrokerage(const NordicCargoCommissionInput& in) const;
    double rateBrokerageByAge(const NordicCargoCommissionInput& in) const;
    double rateExcessForTerm(const NordicCargoCommissionInput& in) const;
    std::vector<std::string> validate(const NordicCargoCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
