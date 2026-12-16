// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull warranty inputs as supplied by the quoting front ends.
struct ApacHullWarrantyInput {
    std::string warranty_no{};
    std::string hull_ref{};
    std::string status_code{};
    std::string remarks{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string peril_code{};
    std::string port_of_discharge{};
    double rate_pct{};
};

/// ApacHullWarrantyRater flags apac hull warranty for the claims handler queue.
class ApacHullWarrantyRater {
public:
    explicit ApacHullWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullWarrantyInput& in) const;
    double rateExcessForPeril(const ApacHullWarrantyInput& in) const;
    double rateReserve(const ApacHullWarrantyInput& in) const;
    double rateLoadingForTerm(const ApacHullWarrantyInput& in) const;
    double rateBrokerageByAge(const ApacHullWarrantyInput& in) const;
    std::vector<std::string> validate(const ApacHullWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
