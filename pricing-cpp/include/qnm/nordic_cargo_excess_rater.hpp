// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo excess inputs as supplied by the quoting front ends.
struct NordicCargoExcessInput {
    std::string excess_no{};
    std::string cargo_ref{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    std::string updated_ts{};
    double reserve_amount{};
    double sum_insured{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string created_by{};
    double deductible_amount{};
};

/// NordicCargoExcessRater approves nordic cargo excess for the claims handler queue.
class NordicCargoExcessRater {
public:
    explicit NordicCargoExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoExcessInput& in) const;
    double rateExcessForPeril(const NordicCargoExcessInput& in) const;
    double rateLevyForTerm(const NordicCargoExcessInput& in) const;
    double rateExcessByClass(const NordicCargoExcessInput& in) const;
    double rateReserveByRoute(const NordicCargoExcessInput& in) const;
    double rateDiscountForPeril(const NordicCargoExcessInput& in) const;
    double rateBrokerageForTerm(const NordicCargoExcessInput& in) const;
    double rateLoadingByAge(const NordicCargoExcessInput& in) const;
    double rateSurchargeByAge(const NordicCargoExcessInput& in) const;
    double rateCommission(const NordicCargoExcessInput& in) const;
    double rateCommissionForTerm(const NordicCargoExcessInput& in) const;
    std::vector<std::string> validate(const NordicCargoExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
