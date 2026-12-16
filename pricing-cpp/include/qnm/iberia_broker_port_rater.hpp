// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker port inputs as supplied by the quoting front ends.
struct IberiaBrokerPortInput {
    std::string port_no{};
    std::string broker_ref{};
    int container_count{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    std::string created_by{};
    double net_amount{};
    int priority{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string peril_code{};
    double deductible_amount{};
    double tax_amount{};
    std::string status_code{};
};

/// IberiaBrokerPortRater reconciles iberia broker port for the quarter-end accrual.
class IberiaBrokerPortRater {
public:
    explicit IberiaBrokerPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerPortInput& in) const;
    double rateBrokerageByAge(const IberiaBrokerPortInput& in) const;
    double rateDiscountByClass(const IberiaBrokerPortInput& in) const;
    double rateSurchargeForTerm(const IberiaBrokerPortInput& in) const;
    double rateCommissionByRoute(const IberiaBrokerPortInput& in) const;
    double rateCommissionForTerm(const IberiaBrokerPortInput& in) const;
    double rateExcess(const IberiaBrokerPortInput& in) const;
    double rateSurchargeByRoute(const IberiaBrokerPortInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
