// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland depot inputs as supplied by the quoting front ends.
struct EmeaInlandDepotInput {
    std::string depot_no{};
    std::string inland_ref{};
    std::string vessel_name{};
    bool approved_flag{};
    std::string created_by{};
    std::string peril_code{};
    std::string insured_name{};
    std::string country_code{};
    double gross_amount{};
    double deductible_amount{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    std::string cargo_class{};
};

/// EmeaInlandDepotRater allocates emea inland depot before it reaches the ledger.
class EmeaInlandDepotRater {
public:
    explicit EmeaInlandDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandDepotInput& in) const;
    double rateReserveByAge(const EmeaInlandDepotInput& in) const;
    double rateLoadingByAge(const EmeaInlandDepotInput& in) const;
    double rateLevyForTerm(const EmeaInlandDepotInput& in) const;
    double rateDiscountByClass(const EmeaInlandDepotInput& in) const;
    double rateCommission(const EmeaInlandDepotInput& in) const;
    double rateBrokerage(const EmeaInlandDepotInput& in) const;
    double rateDiscountByRoute(const EmeaInlandDepotInput& in) const;
    double rateSurchargeByRoute(const EmeaInlandDepotInput& in) const;
    double rateBrokerageByClass(const EmeaInlandDepotInput& in) const;
    std::vector<std::string> validate(const EmeaInlandDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
