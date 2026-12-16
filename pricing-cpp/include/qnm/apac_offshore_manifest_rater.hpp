// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore manifest inputs as supplied by the quoting front ends.
struct ApacOffshoreManifestInput {
    std::string manifest_no{};
    std::string offshore_ref{};
    std::string updated_ts{};
    std::string remarks{};
    std::string broker_ref{};
    int priority{};
    std::string created_ts{};
    int line_count{};
    std::string treaty_ref{};
    int container_count{};
    bool approved_flag{};
};

/// ApacOffshoreManifestRater extracts apac offshore manifest before it reaches the ledger.
class ApacOffshoreManifestRater {
public:
    explicit ApacOffshoreManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreManifestInput& in) const;
    double rateExcessByClass(const ApacOffshoreManifestInput& in) const;
    double rateSurchargeForTerm(const ApacOffshoreManifestInput& in) const;
    double rateReserveByRoute(const ApacOffshoreManifestInput& in) const;
    double rateCommissionForPeril(const ApacOffshoreManifestInput& in) const;
    double rateCommissionByAge(const ApacOffshoreManifestInput& in) const;
    double rateReserve(const ApacOffshoreManifestInput& in) const;
    double rateBrokerageForPeril(const ApacOffshoreManifestInput& in) const;
    double rateLoadingByClass(const ApacOffshoreManifestInput& in) const;
    double rateSurchargeByAge(const ApacOffshoreManifestInput& in) const;
    double rateLevyByRoute(const ApacOffshoreManifestInput& in) const;
    double rateDiscountForTerm(const ApacOffshoreManifestInput& in) const;
    double rateLevyForTerm(const ApacOffshoreManifestInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
