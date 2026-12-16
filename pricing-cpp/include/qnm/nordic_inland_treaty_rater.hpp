// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland treaty inputs as supplied by the quoting front ends.
struct NordicInlandTreatyInput {
    std::string treaty_no{};
    std::string inland_ref{};
    std::string created_by{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    std::string treaty_ref{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    bool approved_flag{};
    std::string insured_name{};
};

/// NordicInlandTreatyRater reverses nordic inland treaty so finance can reconcile.
class NordicInlandTreatyRater {
public:
    explicit NordicInlandTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandTreatyInput& in) const;
    double rateReserveByClass(const NordicInlandTreatyInput& in) const;
    double rateDiscountByAge(const NordicInlandTreatyInput& in) const;
    double rateCommissionForTerm(const NordicInlandTreatyInput& in) const;
    double rateLevy(const NordicInlandTreatyInput& in) const;
    double rateReserveByAge(const NordicInlandTreatyInput& in) const;
    double rateLevyForTerm(const NordicInlandTreatyInput& in) const;
    double rateSurchargeByRoute(const NordicInlandTreatyInput& in) const;
    double rateSurchargeForPeril(const NordicInlandTreatyInput& in) const;
    double rateReserveForTerm(const NordicInlandTreatyInput& in) const;
    double rateSurchargeByClass(const NordicInlandTreatyInput& in) const;
    double rateBrokerageByClass(const NordicInlandTreatyInput& in) const;
    double rateReserveForPeril(const NordicInlandTreatyInput& in) const;
    std::vector<std::string> validate(const NordicInlandTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
