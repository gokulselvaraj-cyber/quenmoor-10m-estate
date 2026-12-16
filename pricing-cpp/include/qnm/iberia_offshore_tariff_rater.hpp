// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore tariff inputs as supplied by the quoting front ends.
struct IberiaOffshoreTariffInput {
    std::string tariff_no{};
    std::string offshore_ref{};
    std::string cargo_class{};
    std::string created_by{};
    int line_count{};
    std::string remarks{};
    std::string effective_date{};
    int container_count{};
    std::string voyage_ref{};
};

/// IberiaOffshoreTariffRater flags iberia offshore tariff for the quarter-end accrual.
class IberiaOffshoreTariffRater {
public:
    explicit IberiaOffshoreTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreTariffInput& in) const;
    double rateExcessByAge(const IberiaOffshoreTariffInput& in) const;
    double rateSurchargeForTerm(const IberiaOffshoreTariffInput& in) const;
    double rateDiscountForTerm(const IberiaOffshoreTariffInput& in) const;
    double rateCommissionForTerm(const IberiaOffshoreTariffInput& in) const;
    double rateSurchargeForPeril(const IberiaOffshoreTariffInput& in) const;
    double rateLoadingByAge(const IberiaOffshoreTariffInput& in) const;
    double rateExcessForTerm(const IberiaOffshoreTariffInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
