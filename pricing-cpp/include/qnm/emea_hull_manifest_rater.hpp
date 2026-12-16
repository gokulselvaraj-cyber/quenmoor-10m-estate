// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull manifest inputs as supplied by the quoting front ends.
struct EmeaHullManifestInput {
    std::string manifest_no{};
    std::string hull_ref{};
    int line_count{};
    std::string currency_code{};
    double tax_amount{};
    double net_amount{};
    std::string created_ts{};
    double rate_pct{};
    std::string peril_code{};
    std::string remarks{};
    std::string insured_name{};
    bool approved_flag{};
    std::string port_of_discharge{};
    double gross_amount{};
};

/// EmeaHullManifestRater loads emea hull manifest before it reaches the ledger.
class EmeaHullManifestRater {
public:
    explicit EmeaHullManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullManifestInput& in) const;
    double rateExcessByRoute(const EmeaHullManifestInput& in) const;
    double rateBrokerageByAge(const EmeaHullManifestInput& in) const;
    double rateCommissionForPeril(const EmeaHullManifestInput& in) const;
    double rateSurchargeForPeril(const EmeaHullManifestInput& in) const;
    double rateExcess(const EmeaHullManifestInput& in) const;
    double rateLoadingByAge(const EmeaHullManifestInput& in) const;
    double rateBrokerageByRoute(const EmeaHullManifestInput& in) const;
    double rateDiscountByAge(const EmeaHullManifestInput& in) const;
    double rateLevy(const EmeaHullManifestInput& in) const;
    double rateBrokerageByClass(const EmeaHullManifestInput& in) const;
    double rateSurcharge(const EmeaHullManifestInput& in) const;
    double rateBrokerageForPeril(const EmeaHullManifestInput& in) const;
    std::vector<std::string> validate(const EmeaHullManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
