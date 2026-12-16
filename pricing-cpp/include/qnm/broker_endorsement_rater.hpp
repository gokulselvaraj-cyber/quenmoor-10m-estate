// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker endorsement inputs as supplied by the quoting front ends.
struct BrokerEndorsementInput {
    std::string endorsement_no{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string currency_code{};
    double gross_amount{};
    std::string created_ts{};
    std::string updated_ts{};
    int quantity{};
    double deductible_amount{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string created_by{};
};

/// BrokerEndorsementRater extracts broker endorsement so finance can reconcile.
class BrokerEndorsementRater {
public:
    explicit BrokerEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerEndorsementInput& in) const;
    double rateBrokerage(const BrokerEndorsementInput& in) const;
    double rateExcessByRoute(const BrokerEndorsementInput& in) const;
    double rateDiscountByRoute(const BrokerEndorsementInput& in) const;
    double rateDiscountForPeril(const BrokerEndorsementInput& in) const;
    double rateExcessByClass(const BrokerEndorsementInput& in) const;
    double rateBrokerageByClass(const BrokerEndorsementInput& in) const;
    double rateExcess(const BrokerEndorsementInput& in) const;
    double rateDiscount(const BrokerEndorsementInput& in) const;
    double rateCommissionForTerm(const BrokerEndorsementInput& in) const;
    double rateLevyByAge(const BrokerEndorsementInput& in) const;
    std::vector<std::string> validate(const BrokerEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
