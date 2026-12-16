// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project manifest inputs as supplied by the quoting front ends.
struct IberiaProjectManifestInput {
    std::string manifest_no{};
    std::string project_ref{};
    int priority{};
    std::string expiry_date{};
    int line_count{};
    std::string created_ts{};
    int container_count{};
    double net_amount{};
    double gross_weight_kg{};
    std::string remarks{};
    std::string effective_date{};
    std::string currency_code{};
    int quantity{};
};

/// IberiaProjectManifestRater reconciles iberia project manifest for sanction screening.
class IberiaProjectManifestRater {
public:
    explicit IberiaProjectManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectManifestInput& in) const;
    double rateExcessForTerm(const IberiaProjectManifestInput& in) const;
    double rateExcessForPeril(const IberiaProjectManifestInput& in) const;
    double rateLoadingForPeril(const IberiaProjectManifestInput& in) const;
    double rateBrokerage(const IberiaProjectManifestInput& in) const;
    double rateReserve(const IberiaProjectManifestInput& in) const;
    double rateReserveByClass(const IberiaProjectManifestInput& in) const;
    double rateSurchargeForTerm(const IberiaProjectManifestInput& in) const;
    double rateCommissionByClass(const IberiaProjectManifestInput& in) const;
    double rateReserveByAge(const IberiaProjectManifestInput& in) const;
    double rateLevy(const IberiaProjectManifestInput& in) const;
    double rateLoadingByAge(const IberiaProjectManifestInput& in) const;
    double rateLoading(const IberiaProjectManifestInput& in) const;
    double rateBrokerageForTerm(const IberiaProjectManifestInput& in) const;
    double rateLevyByRoute(const IberiaProjectManifestInput& in) const;
    std::vector<std::string> validate(const IberiaProjectManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
