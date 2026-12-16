// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine manifest inputs as supplied by the quoting front ends.
struct NordicMarineManifestInput {
    std::string manifest_no{};
    std::string marine_ref{};
    std::string settlement_date{};
    bool approved_flag{};
    int container_count{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string created_ts{};
    std::string contact_email{};
};

/// NordicMarineManifestRater screens nordic marine manifest when the surveyor report arrives.
class NordicMarineManifestRater {
public:
    explicit NordicMarineManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineManifestInput& in) const;
    double rateCommissionForPeril(const NordicMarineManifestInput& in) const;
    double rateBrokerageForTerm(const NordicMarineManifestInput& in) const;
    double rateSurchargeByRoute(const NordicMarineManifestInput& in) const;
    double rateReserveForTerm(const NordicMarineManifestInput& in) const;
    double rateReserve(const NordicMarineManifestInput& in) const;
    std::vector<std::string> validate(const NordicMarineManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
