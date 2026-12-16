// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo manifest inputs as supplied by the quoting front ends.
struct AmerCargoManifestInput {
    std::string manifest_no{};
    std::string cargo_ref{};
    std::string cargo_class{};
    std::string settlement_date{};
    double gross_amount{};
    int line_count{};
    bool lien_flag{};
    std::string country_code{};
    std::string effective_date{};
    std::string remarks{};
    std::string port_of_loading{};
    bool approved_flag{};
};

/// AmerCargoManifestRater reports on amer cargo manifest before it reaches the ledger.
class AmerCargoManifestRater {
public:
    explicit AmerCargoManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoManifestInput& in) const;
    double rateDiscountForPeril(const AmerCargoManifestInput& in) const;
    double rateReserveForPeril(const AmerCargoManifestInput& in) const;
    double rateReserveByClass(const AmerCargoManifestInput& in) const;
    double rateBrokerageByRoute(const AmerCargoManifestInput& in) const;
    double rateBrokerageForTerm(const AmerCargoManifestInput& in) const;
    double rateReserve(const AmerCargoManifestInput& in) const;
    double rateReserveByAge(const AmerCargoManifestInput& in) const;
    double rateDiscountByAge(const AmerCargoManifestInput& in) const;
    double rateLoadingByClass(const AmerCargoManifestInput& in) const;
    double rateSurchargeForPeril(const AmerCargoManifestInput& in) const;
    double rateReserveForTerm(const AmerCargoManifestInput& in) const;
    double rateLevyByAge(const AmerCargoManifestInput& in) const;
    double rateCommission(const AmerCargoManifestInput& in) const;
    std::vector<std::string> validate(const AmerCargoManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
