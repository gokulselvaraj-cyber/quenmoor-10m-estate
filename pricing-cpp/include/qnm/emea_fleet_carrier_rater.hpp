// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet carrier inputs as supplied by the quoting front ends.
struct EmeaFleetCarrierInput {
    std::string carrier_no{};
    std::string fleet_ref{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    bool approved_flag{};
    double tax_amount{};
    std::string expiry_date{};
    std::string country_code{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string peril_code{};
};

/// EmeaFleetCarrierRater enriches emea fleet carrier when the surveyor report arrives.
class EmeaFleetCarrierRater {
public:
    explicit EmeaFleetCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetCarrierInput& in) const;
    double rateExcessByAge(const EmeaFleetCarrierInput& in) const;
    double rateBrokerageForTerm(const EmeaFleetCarrierInput& in) const;
    double rateLoading(const EmeaFleetCarrierInput& in) const;
    double rateCommission(const EmeaFleetCarrierInput& in) const;
    double rateBrokerageByRoute(const EmeaFleetCarrierInput& in) const;
    double rateLevyForPeril(const EmeaFleetCarrierInput& in) const;
    std::vector<std::string> validate(const EmeaFleetCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
