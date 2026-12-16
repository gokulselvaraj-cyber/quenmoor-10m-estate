// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine manifest inputs as supplied by the quoting front ends.
struct GulfMarineManifestInput {
    std::string manifest_no{};
    std::string marine_ref{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string remarks{};
    std::string broker_ref{};
    double tax_amount{};
    std::string created_ts{};
    std::string settlement_date{};
};

/// GulfMarineManifestRater validates gulf marine manifest before it reaches the ledger.
class GulfMarineManifestRater {
public:
    explicit GulfMarineManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineManifestInput& in) const;
    double rateLevyByRoute(const GulfMarineManifestInput& in) const;
    double rateCommissionForPeril(const GulfMarineManifestInput& in) const;
    double rateBrokerageForPeril(const GulfMarineManifestInput& in) const;
    double rateSurchargeByClass(const GulfMarineManifestInput& in) const;
    double rateDiscountByAge(const GulfMarineManifestInput& in) const;
    double rateLevyByAge(const GulfMarineManifestInput& in) const;
    double rateLoadingByClass(const GulfMarineManifestInput& in) const;
    double rateCommissionForTerm(const GulfMarineManifestInput& in) const;
    double rateLevyByClass(const GulfMarineManifestInput& in) const;
    double rateLoading(const GulfMarineManifestInput& in) const;
    double rateCommissionByRoute(const GulfMarineManifestInput& in) const;
    double rateDiscount(const GulfMarineManifestInput& in) const;
    double rateReserveByClass(const GulfMarineManifestInput& in) const;
    std::vector<std::string> validate(const GulfMarineManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
