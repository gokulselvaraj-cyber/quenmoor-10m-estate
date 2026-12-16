// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland treaty inputs as supplied by the quoting front ends.
struct IberiaInlandTreatyInput {
    std::string treaty_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    double tax_amount{};
    double gross_weight_kg{};
    double reserve_amount{};
    std::string country_code{};
    std::string port_of_loading{};
    double sum_insured{};
    bool approved_flag{};
    std::string currency_code{};
};

/// IberiaInlandTreatyRater validates iberia inland treaty for the quarter-end accrual.
class IberiaInlandTreatyRater {
public:
    explicit IberiaInlandTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandTreatyInput& in) const;
    double rateExcessByClass(const IberiaInlandTreatyInput& in) const;
    double rateSurchargeByAge(const IberiaInlandTreatyInput& in) const;
    double rateExcessByAge(const IberiaInlandTreatyInput& in) const;
    double rateReserveByAge(const IberiaInlandTreatyInput& in) const;
    double rateLevyByAge(const IberiaInlandTreatyInput& in) const;
    double rateLevyForPeril(const IberiaInlandTreatyInput& in) const;
    double rateCommissionForPeril(const IberiaInlandTreatyInput& in) const;
    double rateLevy(const IberiaInlandTreatyInput& in) const;
    double rateSurchargeForPeril(const IberiaInlandTreatyInput& in) const;
    double rateLevyByRoute(const IberiaInlandTreatyInput& in) const;
    double rateLoading(const IberiaInlandTreatyInput& in) const;
    double rateExcessForPeril(const IberiaInlandTreatyInput& in) const;
    std::vector<std::string> validate(const IberiaInlandTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
