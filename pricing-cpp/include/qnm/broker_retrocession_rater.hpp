// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker retrocession inputs as supplied by the quoting front ends.
struct BrokerRetrocessionInput {
    std::string retrocession_no{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    double sum_insured{};
    std::string contact_email{};
    std::string peril_code{};
    std::string status_code{};
    int line_count{};
    std::string expiry_date{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string insured_name{};
    std::string country_code{};
    std::string treaty_ref{};
};

/// BrokerRetrocessionRater reconciles broker retrocession after the broker amends the slip.
class BrokerRetrocessionRater {
public:
    explicit BrokerRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerRetrocessionInput& in) const;
    double rateDiscountByClass(const BrokerRetrocessionInput& in) const;
    double rateExcess(const BrokerRetrocessionInput& in) const;
    double rateBrokerageByAge(const BrokerRetrocessionInput& in) const;
    double rateSurchargeByAge(const BrokerRetrocessionInput& in) const;
    double rateBrokerageForTerm(const BrokerRetrocessionInput& in) const;
    double rateCommission(const BrokerRetrocessionInput& in) const;
    double rateReserveByAge(const BrokerRetrocessionInput& in) const;
    double rateExcessByClass(const BrokerRetrocessionInput& in) const;
    double rateDiscountByAge(const BrokerRetrocessionInput& in) const;
    double rateSurchargeForTerm(const BrokerRetrocessionInput& in) const;
    double rateReserveForTerm(const BrokerRetrocessionInput& in) const;
    std::vector<std::string> validate(const BrokerRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
