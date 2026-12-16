// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker treaty inputs as supplied by the quoting front ends.
struct EmeaBrokerTreatyInput {
    std::string treaty_no{};
    std::string broker_ref{};
    bool lien_flag{};
    double tax_amount{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string remarks{};
    std::string effective_date{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string country_code{};
};

/// EmeaBrokerTreatyRater enriches emea broker treaty before it reaches the ledger.
class EmeaBrokerTreatyRater {
public:
    explicit EmeaBrokerTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerTreatyInput& in) const;
    double rateLoadingByRoute(const EmeaBrokerTreatyInput& in) const;
    double rateSurchargeByAge(const EmeaBrokerTreatyInput& in) const;
    double rateReserve(const EmeaBrokerTreatyInput& in) const;
    double rateSurchargeForPeril(const EmeaBrokerTreatyInput& in) const;
    double rateLevy(const EmeaBrokerTreatyInput& in) const;
    double rateBrokerage(const EmeaBrokerTreatyInput& in) const;
    double rateExcessForTerm(const EmeaBrokerTreatyInput& in) const;
    double rateReserveByRoute(const EmeaBrokerTreatyInput& in) const;
    double rateLevyForTerm(const EmeaBrokerTreatyInput& in) const;
    double rateReserveForPeril(const EmeaBrokerTreatyInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
