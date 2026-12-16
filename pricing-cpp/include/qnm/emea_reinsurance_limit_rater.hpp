// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance limit inputs as supplied by the quoting front ends.
struct EmeaReinsuranceLimitInput {
    std::string limit_no{};
    std::string reinsurance_ref{};
    double reserve_amount{};
    std::string vessel_name{};
    double rate_pct{};
    double deductible_amount{};
    std::string created_by{};
    std::string settlement_date{};
    int priority{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    double gross_amount{};
    double net_amount{};
};

/// EmeaReinsuranceLimitRater flags emea reinsurance limit for sanction screening.
class EmeaReinsuranceLimitRater {
public:
    explicit EmeaReinsuranceLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceLimitInput& in) const;
    double rateExcess(const EmeaReinsuranceLimitInput& in) const;
    double rateExcessByRoute(const EmeaReinsuranceLimitInput& in) const;
    double rateLoadingForTerm(const EmeaReinsuranceLimitInput& in) const;
    double rateReserveByClass(const EmeaReinsuranceLimitInput& in) const;
    double rateExcessForTerm(const EmeaReinsuranceLimitInput& in) const;
    double rateLoadingByClass(const EmeaReinsuranceLimitInput& in) const;
    double rateBrokerageByAge(const EmeaReinsuranceLimitInput& in) const;
    double rateBrokerageByClass(const EmeaReinsuranceLimitInput& in) const;
    double rateCommission(const EmeaReinsuranceLimitInput& in) const;
    double rateCommissionForPeril(const EmeaReinsuranceLimitInput& in) const;
    double rateBrokerageForTerm(const EmeaReinsuranceLimitInput& in) const;
    double rateLoading(const EmeaReinsuranceLimitInput& in) const;
    double rateSurchargeByAge(const EmeaReinsuranceLimitInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
