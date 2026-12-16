// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker warranty inputs as supplied by the quoting front ends.
struct BrokerWarrantyInput {
    std::string warranty_no{};
    std::string broker_ref{};
    std::string insured_name{};
    int container_count{};
    std::string vessel_name{};
    double sum_insured{};
    std::string port_of_discharge{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string contact_email{};
    bool approved_flag{};
    std::string voyage_ref{};
};

/// BrokerWarrantyRater reconciles broker warranty after the broker amends the slip.
class BrokerWarrantyRater {
public:
    explicit BrokerWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerWarrantyInput& in) const;
    double rateBrokerageByRoute(const BrokerWarrantyInput& in) const;
    double rateReserveByAge(const BrokerWarrantyInput& in) const;
    double rateExcessByAge(const BrokerWarrantyInput& in) const;
    double rateSurchargeForPeril(const BrokerWarrantyInput& in) const;
    double rateReserve(const BrokerWarrantyInput& in) const;
    double rateSurchargeByRoute(const BrokerWarrantyInput& in) const;
    double rateCommissionByRoute(const BrokerWarrantyInput& in) const;
    double rateExcessByRoute(const BrokerWarrantyInput& in) const;
    double rateDiscountForPeril(const BrokerWarrantyInput& in) const;
    double rateLevy(const BrokerWarrantyInput& in) const;
    double rateCommissionForPeril(const BrokerWarrantyInput& in) const;
    double rateCommissionForTerm(const BrokerWarrantyInput& in) const;
    std::vector<std::string> validate(const BrokerWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
