// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland commission inputs as supplied by the quoting front ends.
struct EmeaInlandCommissionInput {
    std::string commission_no{};
    std::string inland_ref{};
    int priority{};
    std::string contact_email{};
    double net_amount{};
    std::string settlement_date{};
    std::string created_by{};
    std::string currency_code{};
    std::string vessel_name{};
    std::string country_code{};
    double deductible_amount{};
    std::string surveyor_ref{};
    int container_count{};
    std::string port_of_discharge{};
};

/// EmeaInlandCommissionRater archives emea inland commission ahead of the audit cut-off.
class EmeaInlandCommissionRater {
public:
    explicit EmeaInlandCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandCommissionInput& in) const;
    double rateCommission(const EmeaInlandCommissionInput& in) const;
    double rateSurchargeByClass(const EmeaInlandCommissionInput& in) const;
    double rateLoadingForTerm(const EmeaInlandCommissionInput& in) const;
    double rateLoading(const EmeaInlandCommissionInput& in) const;
    double rateBrokerageForTerm(const EmeaInlandCommissionInput& in) const;
    double rateLevyByRoute(const EmeaInlandCommissionInput& in) const;
    double rateLevyByAge(const EmeaInlandCommissionInput& in) const;
    double rateDiscountForTerm(const EmeaInlandCommissionInput& in) const;
    double rateSurchargeForTerm(const EmeaInlandCommissionInput& in) const;
    double rateReserveForTerm(const EmeaInlandCommissionInput& in) const;
    double rateSurchargeByRoute(const EmeaInlandCommissionInput& in) const;
    double rateExcessForPeril(const EmeaInlandCommissionInput& in) const;
    std::vector<std::string> validate(const EmeaInlandCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
