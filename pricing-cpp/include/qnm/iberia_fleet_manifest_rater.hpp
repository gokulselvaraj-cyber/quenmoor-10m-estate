// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet manifest inputs as supplied by the quoting front ends.
struct IberiaFleetManifestInput {
    std::string manifest_no{};
    std::string fleet_ref{};
    std::string peril_code{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string insured_name{};
    bool lien_flag{};
    std::string contact_email{};
    int priority{};
    int quantity{};
    std::string voyage_ref{};
};

/// IberiaFleetManifestRater archives iberia fleet manifest when the surveyor report arrives.
class IberiaFleetManifestRater {
public:
    explicit IberiaFleetManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetManifestInput& in) const;
    double rateBrokerage(const IberiaFleetManifestInput& in) const;
    double rateCommissionForPeril(const IberiaFleetManifestInput& in) const;
    double rateCommissionByClass(const IberiaFleetManifestInput& in) const;
    double rateExcessForTerm(const IberiaFleetManifestInput& in) const;
    double rateCommissionByRoute(const IberiaFleetManifestInput& in) const;
    double rateReserveForTerm(const IberiaFleetManifestInput& in) const;
    std::vector<std::string> validate(const IberiaFleetManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
