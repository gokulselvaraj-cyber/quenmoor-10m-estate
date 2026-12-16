// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore condition inputs as supplied by the quoting front ends.
struct ApacOffshoreConditionInput {
    std::string condition_no{};
    std::string offshore_ref{};
    double sum_insured{};
    double net_amount{};
    int line_count{};
    double tax_amount{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    bool approved_flag{};
};

/// ApacOffshoreConditionRater screens apac offshore condition for the monthly bordereau.
class ApacOffshoreConditionRater {
public:
    explicit ApacOffshoreConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreConditionInput& in) const;
    double rateSurchargeByRoute(const ApacOffshoreConditionInput& in) const;
    double rateExcessForTerm(const ApacOffshoreConditionInput& in) const;
    double rateReserveForTerm(const ApacOffshoreConditionInput& in) const;
    double rateSurchargeByAge(const ApacOffshoreConditionInput& in) const;
    double rateLevyByClass(const ApacOffshoreConditionInput& in) const;
    double rateSurchargeForTerm(const ApacOffshoreConditionInput& in) const;
    double rateReserveByAge(const ApacOffshoreConditionInput& in) const;
    double rateCommissionByAge(const ApacOffshoreConditionInput& in) const;
    double rateDiscountForTerm(const ApacOffshoreConditionInput& in) const;
    double rateCommission(const ApacOffshoreConditionInput& in) const;
    double rateBrokerageByRoute(const ApacOffshoreConditionInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
