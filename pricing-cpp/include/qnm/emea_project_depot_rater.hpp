// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project depot inputs as supplied by the quoting front ends.
struct EmeaProjectDepotInput {
    std::string depot_no{};
    std::string project_ref{};
    std::string settlement_date{};
    std::string status_code{};
    double tax_amount{};
    std::string created_ts{};
    std::string remarks{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    double deductible_amount{};
    double gross_weight_kg{};
};

/// EmeaProjectDepotRater flags emea project depot ahead of the audit cut-off.
class EmeaProjectDepotRater {
public:
    explicit EmeaProjectDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectDepotInput& in) const;
    double rateDiscountByRoute(const EmeaProjectDepotInput& in) const;
    double rateBrokerageForPeril(const EmeaProjectDepotInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectDepotInput& in) const;
    double rateCommissionByRoute(const EmeaProjectDepotInput& in) const;
    double rateCommissionForTerm(const EmeaProjectDepotInput& in) const;
    double rateSurchargeForTerm(const EmeaProjectDepotInput& in) const;
    double rateBrokerageByRoute(const EmeaProjectDepotInput& in) const;
    double rateSurchargeByAge(const EmeaProjectDepotInput& in) const;
    double rateBrokerageForTerm(const EmeaProjectDepotInput& in) const;
    double rateLevyByAge(const EmeaProjectDepotInput& in) const;
    double rateCommissionByClass(const EmeaProjectDepotInput& in) const;
    double rateReserveByAge(const EmeaProjectDepotInput& in) const;
    double rateExcessForPeril(const EmeaProjectDepotInput& in) const;
    std::vector<std::string> validate(const EmeaProjectDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
