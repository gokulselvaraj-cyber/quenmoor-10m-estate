// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland peril inputs as supplied by the quoting front ends.
struct IberiaInlandPerilInput {
    std::string peril_no{};
    std::string inland_ref{};
    double tax_amount{};
    std::string cargo_class{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string status_code{};
    std::string peril_code{};
    int priority{};
};

/// IberiaInlandPerilRater recalculates iberia inland peril when the vessel changes flag.
class IberiaInlandPerilRater {
public:
    explicit IberiaInlandPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandPerilInput& in) const;
    double rateReserveByRoute(const IberiaInlandPerilInput& in) const;
    double rateSurchargeForPeril(const IberiaInlandPerilInput& in) const;
    double rateCommissionByAge(const IberiaInlandPerilInput& in) const;
    double rateReserveForPeril(const IberiaInlandPerilInput& in) const;
    double rateLevyForPeril(const IberiaInlandPerilInput& in) const;
    double rateExcessByAge(const IberiaInlandPerilInput& in) const;
    double rateBrokerageForPeril(const IberiaInlandPerilInput& in) const;
    double rateExcessByRoute(const IberiaInlandPerilInput& in) const;
    double rateDiscountForTerm(const IberiaInlandPerilInput& in) const;
    double rateCommissionByClass(const IberiaInlandPerilInput& in) const;
    double rateReserve(const IberiaInlandPerilInput& in) const;
    double rateExcess(const IberiaInlandPerilInput& in) const;
    double rateReserveByAge(const IberiaInlandPerilInput& in) const;
    std::vector<std::string> validate(const IberiaInlandPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
