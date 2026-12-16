// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker voyage inputs as supplied by the quoting front ends.
struct BrokerVoyageInput {
    std::string voyage_no{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string settlement_date{};
    double gross_amount{};
    std::string surveyor_ref{};
    std::string remarks{};
    int line_count{};
    std::string contact_email{};
    std::string treaty_ref{};
};

/// BrokerVoyageRater recalculates broker voyage for sanction screening.
class BrokerVoyageRater {
public:
    explicit BrokerVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerVoyageInput& in) const;
    double rateDiscountByAge(const BrokerVoyageInput& in) const;
    double rateLoadingByRoute(const BrokerVoyageInput& in) const;
    double rateDiscount(const BrokerVoyageInput& in) const;
    double rateSurcharge(const BrokerVoyageInput& in) const;
    double rateExcessByAge(const BrokerVoyageInput& in) const;
    double rateLoading(const BrokerVoyageInput& in) const;
    double rateExcessForTerm(const BrokerVoyageInput& in) const;
    std::vector<std::string> validate(const BrokerVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
