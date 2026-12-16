// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine reserve inputs as supplied by the quoting front ends.
struct NordicMarineReserveInput {
    std::string reserve_no{};
    std::string marine_ref{};
    bool lien_flag{};
    double tax_amount{};
    std::string voyage_ref{};
    std::string vessel_name{};
    double gross_amount{};
    std::string created_by{};
    std::string status_code{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string peril_code{};
    std::string settlement_date{};
    std::string effective_date{};
};

/// NordicMarineReserveRater recalculates nordic marine reserve for the quarter-end accrual.
class NordicMarineReserveRater {
public:
    explicit NordicMarineReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineReserveInput& in) const;
    double rateBrokerageForPeril(const NordicMarineReserveInput& in) const;
    double rateDiscountByRoute(const NordicMarineReserveInput& in) const;
    double rateSurcharge(const NordicMarineReserveInput& in) const;
    double rateCommission(const NordicMarineReserveInput& in) const;
    double rateCommissionByAge(const NordicMarineReserveInput& in) const;
    double rateLoadingByAge(const NordicMarineReserveInput& in) const;
    double rateReserve(const NordicMarineReserveInput& in) const;
    double rateSurchargeForPeril(const NordicMarineReserveInput& in) const;
    std::vector<std::string> validate(const NordicMarineReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
