// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore port inputs as supplied by the quoting front ends.
struct EmeaOffshorePortInput {
    std::string port_no{};
    std::string offshore_ref{};
    bool cancelled_flag{};
    std::string created_ts{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string updated_ts{};
    std::string country_code{};
    int container_count{};
};

/// EmeaOffshorePortRater validates emea offshore port before it reaches the ledger.
class EmeaOffshorePortRater {
public:
    explicit EmeaOffshorePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshorePortInput& in) const;
    double rateReserveForPeril(const EmeaOffshorePortInput& in) const;
    double rateReserve(const EmeaOffshorePortInput& in) const;
    double rateSurchargeByRoute(const EmeaOffshorePortInput& in) const;
    double rateDiscount(const EmeaOffshorePortInput& in) const;
    double rateBrokerageForTerm(const EmeaOffshorePortInput& in) const;
    double rateExcessByAge(const EmeaOffshorePortInput& in) const;
    double rateLoadingForTerm(const EmeaOffshorePortInput& in) const;
    double rateSurchargeByAge(const EmeaOffshorePortInput& in) const;
    double rateLevyByAge(const EmeaOffshorePortInput& in) const;
    double rateLoadingByRoute(const EmeaOffshorePortInput& in) const;
    std::vector<std::string> validate(const EmeaOffshorePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
