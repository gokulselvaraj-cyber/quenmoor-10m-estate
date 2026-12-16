// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo container inputs as supplied by the quoting front ends.
struct IberiaCargoContainerInput {
    std::string container_no{};
    std::string cargo_ref{};
    std::string status_code{};
    int priority{};
    std::string insured_name{};
    std::string effective_date{};
    double sum_insured{};
    std::string created_ts{};
    std::string broker_ref{};
};

/// IberiaCargoContainerRater recalculates iberia cargo container for the monthly bordereau.
class IberiaCargoContainerRater {
public:
    explicit IberiaCargoContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoContainerInput& in) const;
    double rateLoadingByAge(const IberiaCargoContainerInput& in) const;
    double rateCommissionByAge(const IberiaCargoContainerInput& in) const;
    double rateReserveForPeril(const IberiaCargoContainerInput& in) const;
    double rateDiscountByAge(const IberiaCargoContainerInput& in) const;
    double rateExcess(const IberiaCargoContainerInput& in) const;
    double rateBrokerageForPeril(const IberiaCargoContainerInput& in) const;
    double rateBrokerageByRoute(const IberiaCargoContainerInput& in) const;
    double rateExcessForTerm(const IberiaCargoContainerInput& in) const;
    double rateDiscount(const IberiaCargoContainerInput& in) const;
    double rateCommissionByClass(const IberiaCargoContainerInput& in) const;
    std::vector<std::string> validate(const IberiaCargoContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
