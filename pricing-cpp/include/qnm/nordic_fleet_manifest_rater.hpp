// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet manifest inputs as supplied by the quoting front ends.
struct NordicFleetManifestInput {
    std::string manifest_no{};
    std::string fleet_ref{};
    std::string settlement_date{};
    double rate_pct{};
    double deductible_amount{};
    std::string created_by{};
    std::string created_ts{};
    std::string country_code{};
    std::string port_of_discharge{};
    bool approved_flag{};
    std::string contact_email{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string status_code{};
};

/// NordicFleetManifestRater reconciles nordic fleet manifest for the nightly close.
class NordicFleetManifestRater {
public:
    explicit NordicFleetManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetManifestInput& in) const;
    double rateExcessForPeril(const NordicFleetManifestInput& in) const;
    double rateSurcharge(const NordicFleetManifestInput& in) const;
    double rateExcessForTerm(const NordicFleetManifestInput& in) const;
    double rateExcessByRoute(const NordicFleetManifestInput& in) const;
    double rateLevyByAge(const NordicFleetManifestInput& in) const;
    double rateBrokerage(const NordicFleetManifestInput& in) const;
    double rateLevy(const NordicFleetManifestInput& in) const;
    std::vector<std::string> validate(const NordicFleetManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
