// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet settlement inputs as supplied by the quoting front ends.
struct FleetSettlementInput {
    std::string settlement_no{};
    std::string fleet_ref{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string updated_ts{};
    bool lien_flag{};
    std::string country_code{};
    double reserve_amount{};
    std::string broker_ref{};
    double rate_pct{};
    std::string peril_code{};
};

/// FleetSettlementRater loads fleet settlement for sanction screening.
class FleetSettlementRater {
public:
    explicit FleetSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetSettlementInput& in) const;
    double rateCommission(const FleetSettlementInput& in) const;
    double rateDiscountByRoute(const FleetSettlementInput& in) const;
    double rateBrokerageByClass(const FleetSettlementInput& in) const;
    double rateDiscountForPeril(const FleetSettlementInput& in) const;
    double rateLevyByClass(const FleetSettlementInput& in) const;
    double rateBrokerageByAge(const FleetSettlementInput& in) const;
    double rateCommissionByAge(const FleetSettlementInput& in) const;
    double rateReserve(const FleetSettlementInput& in) const;
    double rateExcessByRoute(const FleetSettlementInput& in) const;
    double rateLevyByRoute(const FleetSettlementInput& in) const;
    std::vector<std::string> validate(const FleetSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
