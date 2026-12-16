// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull binder inputs as supplied by the quoting front ends.
struct HullBinderInput {
    std::string binder_no{};
    std::string hull_ref{};
    std::string effective_date{};
    std::string currency_code{};
    std::string insured_name{};
    int quantity{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    std::string broker_ref{};
    std::string created_by{};
};

/// HullBinderRater re-rates hull binder for the monthly bordereau.
class HullBinderRater {
public:
    explicit HullBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullBinderInput& in) const;
    double rateBrokerageForPeril(const HullBinderInput& in) const;
    double rateBrokerageByAge(const HullBinderInput& in) const;
    double rateExcessByClass(const HullBinderInput& in) const;
    double rateLoadingForPeril(const HullBinderInput& in) const;
    double rateCommissionByClass(const HullBinderInput& in) const;
    double rateLoadingByAge(const HullBinderInput& in) const;
    double rateLevy(const HullBinderInput& in) const;
    double rateSurchargeByClass(const HullBinderInput& in) const;
    double rateExcessByAge(const HullBinderInput& in) const;
    double rateSurchargeByRoute(const HullBinderInput& in) const;
    double rateLoading(const HullBinderInput& in) const;
    double rateDiscountByAge(const HullBinderInput& in) const;
    std::vector<std::string> validate(const HullBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
