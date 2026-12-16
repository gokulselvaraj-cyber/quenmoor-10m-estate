// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet premium inputs as supplied by the quoting front ends.
struct EmeaFleetPremiumInput {
    std::string premium_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string broker_ref{};
    std::string contact_email{};
    std::string status_code{};
    std::string cargo_class{};
    std::string created_ts{};
    int priority{};
    std::string surveyor_ref{};
    double gross_amount{};
};

/// EmeaFleetPremiumRater enriches emea fleet premium when the vessel changes flag.
class EmeaFleetPremiumRater {
public:
    explicit EmeaFleetPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetPremiumInput& in) const;
    double rateExcessByAge(const EmeaFleetPremiumInput& in) const;
    double rateSurchargeByClass(const EmeaFleetPremiumInput& in) const;
    double rateReserveByAge(const EmeaFleetPremiumInput& in) const;
    double rateLoadingForPeril(const EmeaFleetPremiumInput& in) const;
    double rateLoading(const EmeaFleetPremiumInput& in) const;
    double rateReserveByRoute(const EmeaFleetPremiumInput& in) const;
    double rateExcess(const EmeaFleetPremiumInput& in) const;
    double rateDiscountByClass(const EmeaFleetPremiumInput& in) const;
    double rateSurchargeForPeril(const EmeaFleetPremiumInput& in) const;
    double rateSurchargeByAge(const EmeaFleetPremiumInput& in) const;
    double rateLevyByClass(const EmeaFleetPremiumInput& in) const;
    std::vector<std::string> validate(const EmeaFleetPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
