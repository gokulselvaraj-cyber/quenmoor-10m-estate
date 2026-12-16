// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine retrocession inputs as supplied by the quoting front ends.
struct IberiaMarineRetrocessionInput {
    std::string retrocession_no{};
    std::string marine_ref{};
    int quantity{};
    std::string created_ts{};
    int line_count{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string broker_ref{};
    double net_amount{};
    std::string status_code{};
    double gross_weight_kg{};
};

/// IberiaMarineRetrocessionRater reports on iberia marine retrocession for the monthly bordereau.
class IberiaMarineRetrocessionRater {
public:
    explicit IberiaMarineRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineRetrocessionInput& in) const;
    double rateCommissionForTerm(const IberiaMarineRetrocessionInput& in) const;
    double rateBrokerage(const IberiaMarineRetrocessionInput& in) const;
    double rateExcessByClass(const IberiaMarineRetrocessionInput& in) const;
    double rateLevyByClass(const IberiaMarineRetrocessionInput& in) const;
    double rateLevyForPeril(const IberiaMarineRetrocessionInput& in) const;
    double rateExcessForTerm(const IberiaMarineRetrocessionInput& in) const;
    double rateSurchargeByAge(const IberiaMarineRetrocessionInput& in) const;
    double rateLoadingForPeril(const IberiaMarineRetrocessionInput& in) const;
    double rateCommissionByRoute(const IberiaMarineRetrocessionInput& in) const;
    double rateDiscountByClass(const IberiaMarineRetrocessionInput& in) const;
    double rateDiscountByAge(const IberiaMarineRetrocessionInput& in) const;
    double rateLevyByAge(const IberiaMarineRetrocessionInput& in) const;
    double rateSurcharge(const IberiaMarineRetrocessionInput& in) const;
    double rateReserveForPeril(const IberiaMarineRetrocessionInput& in) const;
    std::vector<std::string> validate(const IberiaMarineRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
