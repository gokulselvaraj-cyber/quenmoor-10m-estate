// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit carrier inputs as supplied by the quoting front ends.
struct TransitCarrierInput {
    std::string carrier_no{};
    std::string transit_ref{};
    std::string status_code{};
    std::string contact_email{};
    int priority{};
    std::string created_ts{};
    std::string insured_name{};
    std::string country_code{};
    std::string settlement_date{};
    std::string voyage_ref{};
    double rate_pct{};
    double tax_amount{};
    std::string remarks{};
};

/// TransitCarrierRater reverses transit carrier before it reaches the ledger.
class TransitCarrierRater {
public:
    explicit TransitCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitCarrierInput& in) const;
    double rateBrokerage(const TransitCarrierInput& in) const;
    double rateCommissionForTerm(const TransitCarrierInput& in) const;
    double rateBrokerageByClass(const TransitCarrierInput& in) const;
    double rateDiscountByClass(const TransitCarrierInput& in) const;
    double rateReserveByRoute(const TransitCarrierInput& in) const;
    double rateCommissionForPeril(const TransitCarrierInput& in) const;
    double rateLevyByAge(const TransitCarrierInput& in) const;
    double rateExcess(const TransitCarrierInput& in) const;
    std::vector<std::string> validate(const TransitCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
