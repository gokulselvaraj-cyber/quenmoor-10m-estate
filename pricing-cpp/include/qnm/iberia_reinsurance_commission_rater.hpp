// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance commission inputs as supplied by the quoting front ends.
struct IberiaReinsuranceCommissionInput {
    std::string commission_no{};
    std::string reinsurance_ref{};
    std::string created_by{};
    double gross_amount{};
    std::string peril_code{};
    double rate_pct{};
    int line_count{};
    double sum_insured{};
    std::string cargo_class{};
};

/// IberiaReinsuranceCommissionRater re-rates iberia reinsurance commission so finance can reconcile.
class IberiaReinsuranceCommissionRater {
public:
    explicit IberiaReinsuranceCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceCommissionInput& in) const;
    double rateLoading(const IberiaReinsuranceCommissionInput& in) const;
    double rateLoadingForPeril(const IberiaReinsuranceCommissionInput& in) const;
    double rateCommissionForPeril(const IberiaReinsuranceCommissionInput& in) const;
    double rateBrokerageByAge(const IberiaReinsuranceCommissionInput& in) const;
    double rateReserveForPeril(const IberiaReinsuranceCommissionInput& in) const;
    double rateReserveByClass(const IberiaReinsuranceCommissionInput& in) const;
    double rateDiscount(const IberiaReinsuranceCommissionInput& in) const;
    double rateLevyByClass(const IberiaReinsuranceCommissionInput& in) const;
    double rateDiscountByAge(const IberiaReinsuranceCommissionInput& in) const;
    double rateBrokerageForTerm(const IberiaReinsuranceCommissionInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
