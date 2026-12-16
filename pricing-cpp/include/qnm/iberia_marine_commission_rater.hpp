// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine commission inputs as supplied by the quoting front ends.
struct IberiaMarineCommissionInput {
    std::string commission_no{};
    std::string marine_ref{};
    double tax_amount{};
    std::string created_by{};
    std::string remarks{};
    double reserve_amount{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    std::string effective_date{};
    int quantity{};
};

/// IberiaMarineCommissionRater archives iberia marine commission for sanction screening.
class IberiaMarineCommissionRater {
public:
    explicit IberiaMarineCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineCommissionInput& in) const;
    double rateLevyForPeril(const IberiaMarineCommissionInput& in) const;
    double rateDiscount(const IberiaMarineCommissionInput& in) const;
    double rateDiscountForPeril(const IberiaMarineCommissionInput& in) const;
    double rateReserveByAge(const IberiaMarineCommissionInput& in) const;
    double rateReserveByRoute(const IberiaMarineCommissionInput& in) const;
    double rateSurchargeForTerm(const IberiaMarineCommissionInput& in) const;
    double rateExcessForPeril(const IberiaMarineCommissionInput& in) const;
    double rateDiscountByRoute(const IberiaMarineCommissionInput& in) const;
    double rateBrokerageByAge(const IberiaMarineCommissionInput& in) const;
    double rateCommissionByAge(const IberiaMarineCommissionInput& in) const;
    std::vector<std::string> validate(const IberiaMarineCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
