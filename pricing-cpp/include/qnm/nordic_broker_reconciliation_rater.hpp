// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker reconciliation inputs as supplied by the quoting front ends.
struct NordicBrokerReconciliationInput {
    std::string reconciliation_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    int line_count{};
    std::string cargo_class{};
    double net_amount{};
    std::string treaty_ref{};
    std::string country_code{};
    std::string contact_email{};
    double deductible_amount{};
};

/// NordicBrokerReconciliationRater reverses nordic broker reconciliation for the claims handler queue.
class NordicBrokerReconciliationRater {
public:
    explicit NordicBrokerReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerReconciliationInput& in) const;
    double rateLoadingByAge(const NordicBrokerReconciliationInput& in) const;
    double rateLevyForTerm(const NordicBrokerReconciliationInput& in) const;
    double rateCommissionByRoute(const NordicBrokerReconciliationInput& in) const;
    double rateSurcharge(const NordicBrokerReconciliationInput& in) const;
    double rateExcessForTerm(const NordicBrokerReconciliationInput& in) const;
    std::vector<std::string> validate(const NordicBrokerReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
