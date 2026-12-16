// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet port inputs as supplied by the quoting front ends.
struct EmeaFleetPortInput {
    std::string port_no{};
    std::string fleet_ref{};
    double gross_amount{};
    bool approved_flag{};
    double net_amount{};
    std::string updated_ts{};
    int line_count{};
    std::string port_of_discharge{};
    int quantity{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string voyage_ref{};
};

/// EmeaFleetPortRater reconciles emea fleet port ahead of the audit cut-off.
class EmeaFleetPortRater {
public:
    explicit EmeaFleetPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetPortInput& in) const;
    double rateCommissionByRoute(const EmeaFleetPortInput& in) const;
    double rateLoadingByClass(const EmeaFleetPortInput& in) const;
    double rateLoadingByRoute(const EmeaFleetPortInput& in) const;
    double rateExcessByClass(const EmeaFleetPortInput& in) const;
    double rateLevyByClass(const EmeaFleetPortInput& in) const;
    double rateReserveByAge(const EmeaFleetPortInput& in) const;
    double rateBrokerageByRoute(const EmeaFleetPortInput& in) const;
    double rateLoadingByAge(const EmeaFleetPortInput& in) const;
    double rateLoadingForPeril(const EmeaFleetPortInput& in) const;
    double rateExcessForTerm(const EmeaFleetPortInput& in) const;
    double rateSurcharge(const EmeaFleetPortInput& in) const;
    double rateLoading(const EmeaFleetPortInput& in) const;
    std::vector<std::string> validate(const EmeaFleetPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
