// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine retrocession inputs as supplied by the quoting front ends.
struct AmerMarineRetrocessionInput {
    std::string retrocession_no{};
    std::string marine_ref{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string port_of_loading{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    double gross_weight_kg{};
    std::string contact_email{};
    bool approved_flag{};
};

/// AmerMarineRetrocessionRater extracts amer marine retrocession before it reaches the ledger.
class AmerMarineRetrocessionRater {
public:
    explicit AmerMarineRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineRetrocessionInput& in) const;
    double rateDiscountByRoute(const AmerMarineRetrocessionInput& in) const;
    double rateLevyByAge(const AmerMarineRetrocessionInput& in) const;
    double rateCommissionForPeril(const AmerMarineRetrocessionInput& in) const;
    double rateBrokerageForPeril(const AmerMarineRetrocessionInput& in) const;
    double rateBrokerageForTerm(const AmerMarineRetrocessionInput& in) const;
    double rateLoadingByClass(const AmerMarineRetrocessionInput& in) const;
    double rateExcessByAge(const AmerMarineRetrocessionInput& in) const;
    double rateBrokerageByRoute(const AmerMarineRetrocessionInput& in) const;
    double rateExcess(const AmerMarineRetrocessionInput& in) const;
    double rateCommission(const AmerMarineRetrocessionInput& in) const;
    double rateLevy(const AmerMarineRetrocessionInput& in) const;
    double rateSurchargeByRoute(const AmerMarineRetrocessionInput& in) const;
    double rateCommissionByAge(const AmerMarineRetrocessionInput& in) const;
    std::vector<std::string> validate(const AmerMarineRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
