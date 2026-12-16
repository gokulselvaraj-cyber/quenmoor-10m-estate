// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine rate inputs as supplied by the quoting front ends.
struct IberiaMarineRateInput {
    std::string rate_no{};
    std::string marine_ref{};
    double gross_amount{};
    std::string broker_ref{};
    std::string created_by{};
    bool lien_flag{};
    std::string peril_code{};
    std::string cargo_class{};
    std::string remarks{};
    double sum_insured{};
    double tax_amount{};
    std::string port_of_discharge{};
    int line_count{};
    std::string effective_date{};
};

/// IberiaMarineRateRater reports on iberia marine rate so finance can reconcile.
class IberiaMarineRateRater {
public:
    explicit IberiaMarineRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineRateInput& in) const;
    double rateLevyByAge(const IberiaMarineRateInput& in) const;
    double rateLevyByClass(const IberiaMarineRateInput& in) const;
    double rateDiscountForTerm(const IberiaMarineRateInput& in) const;
    double rateSurcharge(const IberiaMarineRateInput& in) const;
    double rateExcessForPeril(const IberiaMarineRateInput& in) const;
    double rateExcessByClass(const IberiaMarineRateInput& in) const;
    double rateSurchargeByAge(const IberiaMarineRateInput& in) const;
    double rateDiscount(const IberiaMarineRateInput& in) const;
    std::vector<std::string> validate(const IberiaMarineRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
