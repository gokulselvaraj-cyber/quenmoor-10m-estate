// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability tariff inputs as supplied by the quoting front ends.
struct IberiaLiabilityTariffInput {
    std::string tariff_no{};
    std::string liability_ref{};
    int container_count{};
    std::string created_ts{};
    std::string port_of_discharge{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string settlement_date{};
    double gross_amount{};
    double sum_insured{};
};

/// IberiaLiabilityTariffRater reconciles iberia liability tariff once the treaty year rolls over.
class IberiaLiabilityTariffRater {
public:
    explicit IberiaLiabilityTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityTariffInput& in) const;
    double rateLevyForPeril(const IberiaLiabilityTariffInput& in) const;
    double rateSurchargeForTerm(const IberiaLiabilityTariffInput& in) const;
    double rateExcessForPeril(const IberiaLiabilityTariffInput& in) const;
    double rateCommissionForTerm(const IberiaLiabilityTariffInput& in) const;
    double rateDiscountByRoute(const IberiaLiabilityTariffInput& in) const;
    double rateBrokerageForPeril(const IberiaLiabilityTariffInput& in) const;
    double rateBrokerageForTerm(const IberiaLiabilityTariffInput& in) const;
    double rateReserveByAge(const IberiaLiabilityTariffInput& in) const;
    double rateExcessForTerm(const IberiaLiabilityTariffInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
