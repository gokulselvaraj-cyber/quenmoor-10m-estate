// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet excess inputs as supplied by the quoting front ends.
struct IberiaFleetExcessInput {
    std::string excess_no{};
    std::string fleet_ref{};
    std::string cargo_class{};
    double deductible_amount{};
    bool approved_flag{};
    std::string currency_code{};
    std::string insured_name{};
    double tax_amount{};
    std::string created_ts{};
    std::string updated_ts{};
};

/// IberiaFleetExcessRater reconciles iberia fleet excess so finance can reconcile.
class IberiaFleetExcessRater {
public:
    explicit IberiaFleetExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetExcessInput& in) const;
    double rateExcessByAge(const IberiaFleetExcessInput& in) const;
    double rateSurchargeByClass(const IberiaFleetExcessInput& in) const;
    double rateBrokerageByRoute(const IberiaFleetExcessInput& in) const;
    double rateDiscountByRoute(const IberiaFleetExcessInput& in) const;
    double rateSurchargeForTerm(const IberiaFleetExcessInput& in) const;
    double rateLoadingForPeril(const IberiaFleetExcessInput& in) const;
    double rateSurcharge(const IberiaFleetExcessInput& in) const;
    double rateDiscountByAge(const IberiaFleetExcessInput& in) const;
    double rateLevyByRoute(const IberiaFleetExcessInput& in) const;
    double rateCommissionForPeril(const IberiaFleetExcessInput& in) const;
    double rateLevyForTerm(const IberiaFleetExcessInput& in) const;
    double rateBrokerageByClass(const IberiaFleetExcessInput& in) const;
    double rateBrokerageForTerm(const IberiaFleetExcessInput& in) const;
    std::vector<std::string> validate(const IberiaFleetExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
