// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker excess inputs as supplied by the quoting front ends.
struct BrokerExcessInput {
    std::string excess_no{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string created_ts{};
    double net_amount{};
    std::string contact_email{};
    double rate_pct{};
    double sum_insured{};
    double reserve_amount{};
    std::string port_of_discharge{};
    bool lien_flag{};
    double gross_amount{};
    std::string vessel_name{};
    std::string updated_ts{};
};

/// BrokerExcessRater reconciles broker excess when the surveyor report arrives.
class BrokerExcessRater {
public:
    explicit BrokerExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerExcessInput& in) const;
    double rateLevyForTerm(const BrokerExcessInput& in) const;
    double rateReserveByRoute(const BrokerExcessInput& in) const;
    double rateDiscount(const BrokerExcessInput& in) const;
    double rateExcessByRoute(const BrokerExcessInput& in) const;
    double rateBrokerageByAge(const BrokerExcessInput& in) const;
    double rateCommissionByAge(const BrokerExcessInput& in) const;
    double rateReserveForTerm(const BrokerExcessInput& in) const;
    double rateExcessForPeril(const BrokerExcessInput& in) const;
    double rateDiscountByClass(const BrokerExcessInput& in) const;
    double rateExcessByAge(const BrokerExcessInput& in) const;
    double rateSurchargeForPeril(const BrokerExcessInput& in) const;
    double rateLevyByClass(const BrokerExcessInput& in) const;
    std::vector<std::string> validate(const BrokerExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
