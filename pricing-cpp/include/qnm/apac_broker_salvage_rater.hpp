// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker salvage inputs as supplied by the quoting front ends.
struct ApacBrokerSalvageInput {
    std::string salvage_no{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string effective_date{};
    int quantity{};
    bool approved_flag{};
    double deductible_amount{};
    double tax_amount{};
    std::string country_code{};
};

/// ApacBrokerSalvageRater screens apac broker salvage for the monthly bordereau.
class ApacBrokerSalvageRater {
public:
    explicit ApacBrokerSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerSalvageInput& in) const;
    double rateLevyByAge(const ApacBrokerSalvageInput& in) const;
    double rateBrokerageForPeril(const ApacBrokerSalvageInput& in) const;
    double rateCommissionByAge(const ApacBrokerSalvageInput& in) const;
    double rateLevy(const ApacBrokerSalvageInput& in) const;
    double rateReserveByClass(const ApacBrokerSalvageInput& in) const;
    double rateLevyByRoute(const ApacBrokerSalvageInput& in) const;
    double rateLoadingForTerm(const ApacBrokerSalvageInput& in) const;
    std::vector<std::string> validate(const ApacBrokerSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
