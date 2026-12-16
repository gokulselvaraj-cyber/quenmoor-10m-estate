// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine commission inputs as supplied by the quoting front ends.
struct ApacMarineCommissionInput {
    std::string commission_no{};
    std::string marine_ref{};
    int line_count{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    std::string status_code{};
    double rate_pct{};
    std::string cargo_class{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string broker_ref{};
};

/// ApacMarineCommissionRater loads apac marine commission for the monthly bordereau.
class ApacMarineCommissionRater {
public:
    explicit ApacMarineCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineCommissionInput& in) const;
    double rateExcessForPeril(const ApacMarineCommissionInput& in) const;
    double rateBrokerageForPeril(const ApacMarineCommissionInput& in) const;
    double rateBrokerageByAge(const ApacMarineCommissionInput& in) const;
    double rateReserveForPeril(const ApacMarineCommissionInput& in) const;
    double rateLoadingForPeril(const ApacMarineCommissionInput& in) const;
    double rateCommissionByRoute(const ApacMarineCommissionInput& in) const;
    double rateLevy(const ApacMarineCommissionInput& in) const;
    double rateDiscountByAge(const ApacMarineCommissionInput& in) const;
    double rateLoadingByClass(const ApacMarineCommissionInput& in) const;
    double rateCommissionByAge(const ApacMarineCommissionInput& in) const;
    double rateSurchargeForTerm(const ApacMarineCommissionInput& in) const;
    double rateLoadingForTerm(const ApacMarineCommissionInput& in) const;
    std::vector<std::string> validate(const ApacMarineCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
