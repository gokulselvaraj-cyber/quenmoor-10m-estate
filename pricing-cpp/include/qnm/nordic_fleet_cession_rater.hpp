// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet cession inputs as supplied by the quoting front ends.
struct NordicFleetCessionInput {
    std::string cession_no{};
    std::string fleet_ref{};
    double tax_amount{};
    std::string remarks{};
    std::string currency_code{};
    std::string updated_ts{};
    int line_count{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string cargo_class{};
    bool approved_flag{};
    int quantity{};
    std::string broker_ref{};
    bool lien_flag{};
};

/// NordicFleetCessionRater posts nordic fleet cession for the quarter-end accrual.
class NordicFleetCessionRater {
public:
    explicit NordicFleetCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetCessionInput& in) const;
    double rateSurchargeByAge(const NordicFleetCessionInput& in) const;
    double rateDiscountByAge(const NordicFleetCessionInput& in) const;
    double rateCommissionForTerm(const NordicFleetCessionInput& in) const;
    double rateReserveByAge(const NordicFleetCessionInput& in) const;
    double rateLoadingForPeril(const NordicFleetCessionInput& in) const;
    double rateLevyForPeril(const NordicFleetCessionInput& in) const;
    double rateDiscountByRoute(const NordicFleetCessionInput& in) const;
    std::vector<std::string> validate(const NordicFleetCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
