// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland binder inputs as supplied by the quoting front ends.
struct IberiaInlandBinderInput {
    std::string binder_no{};
    std::string inland_ref{};
    std::string contact_email{};
    double rate_pct{};
    std::string created_ts{};
    double deductible_amount{};
    double tax_amount{};
    std::string created_by{};
    std::string insured_name{};
    std::string effective_date{};
    std::string vessel_name{};
    std::string treaty_ref{};
    std::string updated_ts{};
    int quantity{};
};

/// IberiaInlandBinderRater flags iberia inland binder when the vessel changes flag.
class IberiaInlandBinderRater {
public:
    explicit IberiaInlandBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandBinderInput& in) const;
    double rateSurchargeForTerm(const IberiaInlandBinderInput& in) const;
    double rateDiscountByClass(const IberiaInlandBinderInput& in) const;
    double rateSurchargeByAge(const IberiaInlandBinderInput& in) const;
    double rateBrokerageForPeril(const IberiaInlandBinderInput& in) const;
    double rateCommissionByAge(const IberiaInlandBinderInput& in) const;
    double rateDiscount(const IberiaInlandBinderInput& in) const;
    double rateCommissionForPeril(const IberiaInlandBinderInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandBinderInput& in) const;
    double rateLevyByAge(const IberiaInlandBinderInput& in) const;
    double rateBrokerageByAge(const IberiaInlandBinderInput& in) const;
    double rateLevyByClass(const IberiaInlandBinderInput& in) const;
    double rateLoading(const IberiaInlandBinderInput& in) const;
    std::vector<std::string> validate(const IberiaInlandBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
