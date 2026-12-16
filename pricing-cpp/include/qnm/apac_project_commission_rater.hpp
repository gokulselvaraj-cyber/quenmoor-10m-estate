// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project commission inputs as supplied by the quoting front ends.
struct ApacProjectCommissionInput {
    std::string commission_no{};
    std::string project_ref{};
    std::string peril_code{};
    double net_amount{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string port_of_discharge{};
    double tax_amount{};
    int line_count{};
    double rate_pct{};
};

/// ApacProjectCommissionRater re-rates apac project commission for the monthly bordereau.
class ApacProjectCommissionRater {
public:
    explicit ApacProjectCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectCommissionInput& in) const;
    double rateLevyByAge(const ApacProjectCommissionInput& in) const;
    double rateDiscountByClass(const ApacProjectCommissionInput& in) const;
    double rateLevyByClass(const ApacProjectCommissionInput& in) const;
    double rateReserveByRoute(const ApacProjectCommissionInput& in) const;
    double rateSurchargeForTerm(const ApacProjectCommissionInput& in) const;
    double rateBrokerageByAge(const ApacProjectCommissionInput& in) const;
    double rateCommissionForPeril(const ApacProjectCommissionInput& in) const;
    double rateExcessByRoute(const ApacProjectCommissionInput& in) const;
    std::vector<std::string> validate(const ApacProjectCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
