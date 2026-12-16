// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet salvage inputs as supplied by the quoting front ends.
struct NordicFleetSalvageInput {
    std::string salvage_no{};
    std::string fleet_ref{};
    std::string port_of_loading{};
    std::string created_ts{};
    bool approved_flag{};
    double gross_amount{};
    std::string peril_code{};
    double sum_insured{};
    std::string country_code{};
    double rate_pct{};
    std::string created_by{};
    std::string contact_email{};
};

/// NordicFleetSalvageRater recalculates nordic fleet salvage ahead of the audit cut-off.
class NordicFleetSalvageRater {
public:
    explicit NordicFleetSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetSalvageInput& in) const;
    double rateCommission(const NordicFleetSalvageInput& in) const;
    double rateCommissionForTerm(const NordicFleetSalvageInput& in) const;
    double rateDiscountForPeril(const NordicFleetSalvageInput& in) const;
    double rateLevy(const NordicFleetSalvageInput& in) const;
    double rateReserve(const NordicFleetSalvageInput& in) const;
    double rateBrokerageByAge(const NordicFleetSalvageInput& in) const;
    double rateBrokerageByRoute(const NordicFleetSalvageInput& in) const;
    double rateCommissionByRoute(const NordicFleetSalvageInput& in) const;
    std::vector<std::string> validate(const NordicFleetSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
