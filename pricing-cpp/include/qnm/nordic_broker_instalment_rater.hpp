// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker instalment inputs as supplied by the quoting front ends.
struct NordicBrokerInstalmentInput {
    std::string instalment_no{};
    std::string broker_ref{};
    int container_count{};
    int line_count{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    double deductible_amount{};
    std::string peril_code{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string expiry_date{};
};

/// NordicBrokerInstalmentRater extracts nordic broker instalment ahead of the audit cut-off.
class NordicBrokerInstalmentRater {
public:
    explicit NordicBrokerInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerInstalmentInput& in) const;
    double rateBrokerageByRoute(const NordicBrokerInstalmentInput& in) const;
    double rateSurchargeByAge(const NordicBrokerInstalmentInput& in) const;
    double rateLevy(const NordicBrokerInstalmentInput& in) const;
    double rateLevyForTerm(const NordicBrokerInstalmentInput& in) const;
    double rateExcessByAge(const NordicBrokerInstalmentInput& in) const;
    std::vector<std::string> validate(const NordicBrokerInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
