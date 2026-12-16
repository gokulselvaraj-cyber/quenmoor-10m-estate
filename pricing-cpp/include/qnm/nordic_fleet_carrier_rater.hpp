// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet carrier inputs as supplied by the quoting front ends.
struct NordicFleetCarrierInput {
    std::string carrier_no{};
    std::string fleet_ref{};
    double reserve_amount{};
    std::string created_ts{};
    std::string treaty_ref{};
    bool lien_flag{};
    double rate_pct{};
    double gross_amount{};
    std::string port_of_discharge{};
    std::string effective_date{};
    std::string status_code{};
    double tax_amount{};
    std::string updated_ts{};
};

/// NordicFleetCarrierRater reports on nordic fleet carrier ahead of the audit cut-off.
class NordicFleetCarrierRater {
public:
    explicit NordicFleetCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetCarrierInput& in) const;
    double rateCommission(const NordicFleetCarrierInput& in) const;
    double rateBrokerageForPeril(const NordicFleetCarrierInput& in) const;
    double rateDiscountByAge(const NordicFleetCarrierInput& in) const;
    double rateBrokerageByClass(const NordicFleetCarrierInput& in) const;
    double rateLoadingForTerm(const NordicFleetCarrierInput& in) const;
    double rateBrokerageForTerm(const NordicFleetCarrierInput& in) const;
    double rateLevyByRoute(const NordicFleetCarrierInput& in) const;
    double rateLoadingForPeril(const NordicFleetCarrierInput& in) const;
    std::vector<std::string> validate(const NordicFleetCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
