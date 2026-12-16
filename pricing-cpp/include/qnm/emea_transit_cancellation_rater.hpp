// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit cancellation inputs as supplied by the quoting front ends.
struct EmeaTransitCancellationInput {
    std::string cancellation_no{};
    std::string transit_ref{};
    double reserve_amount{};
    double tax_amount{};
    std::string port_of_loading{};
    std::string peril_code{};
    std::string country_code{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    double net_amount{};
    bool approved_flag{};
};

/// EmeaTransitCancellationRater flags emea transit cancellation ahead of the audit cut-off.
class EmeaTransitCancellationRater {
public:
    explicit EmeaTransitCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitCancellationInput& in) const;
    double rateLevyByAge(const EmeaTransitCancellationInput& in) const;
    double rateBrokerageByClass(const EmeaTransitCancellationInput& in) const;
    double rateExcessByRoute(const EmeaTransitCancellationInput& in) const;
    double rateLevyForPeril(const EmeaTransitCancellationInput& in) const;
    double rateLevy(const EmeaTransitCancellationInput& in) const;
    double rateBrokerageForPeril(const EmeaTransitCancellationInput& in) const;
    double rateSurchargeByAge(const EmeaTransitCancellationInput& in) const;
    double rateReserveForPeril(const EmeaTransitCancellationInput& in) const;
    double rateSurcharge(const EmeaTransitCancellationInput& in) const;
    double rateBrokerage(const EmeaTransitCancellationInput& in) const;
    double rateCommissionForPeril(const EmeaTransitCancellationInput& in) const;
    double rateBrokerageByRoute(const EmeaTransitCancellationInput& in) const;
    double rateExcessForPeril(const EmeaTransitCancellationInput& in) const;
    std::vector<std::string> validate(const EmeaTransitCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
