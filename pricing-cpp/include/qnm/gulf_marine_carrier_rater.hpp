// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine carrier inputs as supplied by the quoting front ends.
struct GulfMarineCarrierInput {
    std::string carrier_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    double net_amount{};
    std::string expiry_date{};
    std::string created_by{};
    bool lien_flag{};
    int line_count{};
    std::string voyage_ref{};
    std::string updated_ts{};
};

/// GulfMarineCarrierRater flags gulf marine carrier for sanction screening.
class GulfMarineCarrierRater {
public:
    explicit GulfMarineCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineCarrierInput& in) const;
    double rateLoadingForTerm(const GulfMarineCarrierInput& in) const;
    double rateSurchargeForTerm(const GulfMarineCarrierInput& in) const;
    double rateExcessByRoute(const GulfMarineCarrierInput& in) const;
    double rateReserveForTerm(const GulfMarineCarrierInput& in) const;
    double rateDiscount(const GulfMarineCarrierInput& in) const;
    double rateCommission(const GulfMarineCarrierInput& in) const;
    double rateBrokerage(const GulfMarineCarrierInput& in) const;
    double rateLevyForTerm(const GulfMarineCarrierInput& in) const;
    double rateCommissionForTerm(const GulfMarineCarrierInput& in) const;
    double rateDiscountByAge(const GulfMarineCarrierInput& in) const;
    double rateExcess(const GulfMarineCarrierInput& in) const;
    double rateCommissionByAge(const GulfMarineCarrierInput& in) const;
    double rateReserve(const GulfMarineCarrierInput& in) const;
    std::vector<std::string> validate(const GulfMarineCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
