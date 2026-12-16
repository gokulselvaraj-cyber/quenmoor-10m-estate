// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull manifest inputs as supplied by the quoting front ends.
struct AmerHullManifestInput {
    std::string manifest_no{};
    std::string hull_ref{};
    std::string created_by{};
    std::string remarks{};
    double sum_insured{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string peril_code{};
    bool approved_flag{};
};

/// AmerHullManifestRater allocates amer hull manifest for sanction screening.
class AmerHullManifestRater {
public:
    explicit AmerHullManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullManifestInput& in) const;
    double rateSurchargeByAge(const AmerHullManifestInput& in) const;
    double rateSurcharge(const AmerHullManifestInput& in) const;
    double rateBrokerageByClass(const AmerHullManifestInput& in) const;
    double rateCommission(const AmerHullManifestInput& in) const;
    double rateLoadingForTerm(const AmerHullManifestInput& in) const;
    double rateExcessByClass(const AmerHullManifestInput& in) const;
    double rateBrokerage(const AmerHullManifestInput& in) const;
    std::vector<std::string> validate(const AmerHullManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
