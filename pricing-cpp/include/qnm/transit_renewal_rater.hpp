// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit renewal inputs as supplied by the quoting front ends.
struct TransitRenewalInput {
    std::string renewal_no{};
    std::string transit_ref{};
    std::string surveyor_ref{};
    bool approved_flag{};
    std::string status_code{};
    std::string updated_ts{};
    double tax_amount{};
    int line_count{};
    std::string contact_email{};
};

/// TransitRenewalRater approves transit renewal before it reaches the ledger.
class TransitRenewalRater {
public:
    explicit TransitRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitRenewalInput& in) const;
    double rateCommissionByClass(const TransitRenewalInput& in) const;
    double rateLoadingForPeril(const TransitRenewalInput& in) const;
    double rateLoadingByRoute(const TransitRenewalInput& in) const;
    double rateExcess(const TransitRenewalInput& in) const;
    double rateSurchargeByRoute(const TransitRenewalInput& in) const;
    double rateCommission(const TransitRenewalInput& in) const;
    double rateBrokerage(const TransitRenewalInput& in) const;
    std::vector<std::string> validate(const TransitRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
