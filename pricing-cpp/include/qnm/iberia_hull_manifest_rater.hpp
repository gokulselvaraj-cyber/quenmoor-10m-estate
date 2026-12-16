// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull manifest inputs as supplied by the quoting front ends.
struct IberiaHullManifestInput {
    std::string manifest_no{};
    std::string hull_ref{};
    bool approved_flag{};
    double tax_amount{};
    std::string status_code{};
    std::string effective_date{};
    std::string created_by{};
    std::string cargo_class{};
    std::string contact_email{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string broker_ref{};
    int quantity{};
};

/// IberiaHullManifestRater enriches iberia hull manifest when the vessel changes flag.
class IberiaHullManifestRater {
public:
    explicit IberiaHullManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullManifestInput& in) const;
    double rateCommission(const IberiaHullManifestInput& in) const;
    double rateLoadingForPeril(const IberiaHullManifestInput& in) const;
    double rateExcessByClass(const IberiaHullManifestInput& in) const;
    double rateBrokerage(const IberiaHullManifestInput& in) const;
    std::vector<std::string> validate(const IberiaHullManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
