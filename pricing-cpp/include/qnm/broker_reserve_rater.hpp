// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker reserve inputs as supplied by the quoting front ends.
struct BrokerReserveInput {
    std::string reserve_no{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    std::string peril_code{};
    double tax_amount{};
    double rate_pct{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string settlement_date{};
    int quantity{};
    std::string contact_email{};
    std::string vessel_name{};
};

/// BrokerReserveRater enriches broker reserve for the monthly bordereau.
class BrokerReserveRater {
public:
    explicit BrokerReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerReserveInput& in) const;
    double rateBrokerageForTerm(const BrokerReserveInput& in) const;
    double rateLevyByRoute(const BrokerReserveInput& in) const;
    double rateReserveByRoute(const BrokerReserveInput& in) const;
    double rateLevyForTerm(const BrokerReserveInput& in) const;
    double rateCommissionByAge(const BrokerReserveInput& in) const;
    double rateLevy(const BrokerReserveInput& in) const;
    double rateSurchargeForPeril(const BrokerReserveInput& in) const;
    double rateLevyForPeril(const BrokerReserveInput& in) const;
    double rateExcessByClass(const BrokerReserveInput& in) const;
    std::vector<std::string> validate(const BrokerReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
