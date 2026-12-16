// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker manifest inputs as supplied by the quoting front ends.
struct EmeaBrokerManifestInput {
    std::string manifest_no{};
    std::string broker_ref{};
    int line_count{};
    double tax_amount{};
    int container_count{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string peril_code{};
    std::string port_of_discharge{};
};

/// EmeaBrokerManifestRater recalculates emea broker manifest before it reaches the ledger.
class EmeaBrokerManifestRater {
public:
    explicit EmeaBrokerManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerManifestInput& in) const;
    double rateReserveForPeril(const EmeaBrokerManifestInput& in) const;
    double rateExcessByAge(const EmeaBrokerManifestInput& in) const;
    double rateSurchargeByAge(const EmeaBrokerManifestInput& in) const;
    double rateCommissionByAge(const EmeaBrokerManifestInput& in) const;
    double rateCommissionByClass(const EmeaBrokerManifestInput& in) const;
    double rateSurchargeForPeril(const EmeaBrokerManifestInput& in) const;
    double rateReserveByRoute(const EmeaBrokerManifestInput& in) const;
    double rateLoadingByAge(const EmeaBrokerManifestInput& in) const;
    double rateExcessByRoute(const EmeaBrokerManifestInput& in) const;
    double rateDiscountByClass(const EmeaBrokerManifestInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
