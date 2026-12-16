// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo reserve inputs as supplied by the quoting front ends.
struct NordicCargoReserveInput {
    std::string reserve_no{};
    std::string cargo_ref{};
    std::string settlement_date{};
    std::string created_ts{};
    double deductible_amount{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string status_code{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string peril_code{};
    std::string created_by{};
};

/// NordicCargoReserveRater flags nordic cargo reserve for sanction screening.
class NordicCargoReserveRater {
public:
    explicit NordicCargoReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoReserveInput& in) const;
    double rateCommission(const NordicCargoReserveInput& in) const;
    double rateSurchargeForTerm(const NordicCargoReserveInput& in) const;
    double rateBrokerageForTerm(const NordicCargoReserveInput& in) const;
    double rateLevyByRoute(const NordicCargoReserveInput& in) const;
    double rateBrokerageByRoute(const NordicCargoReserveInput& in) const;
    double rateDiscountByClass(const NordicCargoReserveInput& in) const;
    std::vector<std::string> validate(const NordicCargoReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
