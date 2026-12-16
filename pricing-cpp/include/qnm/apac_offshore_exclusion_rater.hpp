// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore exclusion inputs as supplied by the quoting front ends.
struct ApacOffshoreExclusionInput {
    std::string exclusion_no{};
    std::string offshore_ref{};
    double net_amount{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string currency_code{};
    int quantity{};
    double reserve_amount{};
    std::string status_code{};
    std::string created_ts{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string remarks{};
    std::string contact_email{};
};

/// ApacOffshoreExclusionRater flags apac offshore exclusion for the monthly bordereau.
class ApacOffshoreExclusionRater {
public:
    explicit ApacOffshoreExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreExclusionInput& in) const;
    double rateReserveForTerm(const ApacOffshoreExclusionInput& in) const;
    double rateLoadingByAge(const ApacOffshoreExclusionInput& in) const;
    double rateCommissionByClass(const ApacOffshoreExclusionInput& in) const;
    double rateBrokerageByClass(const ApacOffshoreExclusionInput& in) const;
    double rateLoadingByRoute(const ApacOffshoreExclusionInput& in) const;
    double rateExcessForTerm(const ApacOffshoreExclusionInput& in) const;
    double rateReserveByClass(const ApacOffshoreExclusionInput& in) const;
    double rateCommissionByRoute(const ApacOffshoreExclusionInput& in) const;
    double rateDiscount(const ApacOffshoreExclusionInput& in) const;
    double rateDiscountForPeril(const ApacOffshoreExclusionInput& in) const;
    double rateReserveByRoute(const ApacOffshoreExclusionInput& in) const;
    double rateCommissionForPeril(const ApacOffshoreExclusionInput& in) const;
    double rateLevyByRoute(const ApacOffshoreExclusionInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
