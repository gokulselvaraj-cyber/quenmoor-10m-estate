// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull warranty inputs as supplied by the quoting front ends.
struct IberiaHullWarrantyInput {
    std::string warranty_no{};
    std::string hull_ref{};
    double rate_pct{};
    int container_count{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string peril_code{};
    bool cancelled_flag{};
    bool lien_flag{};
};

/// IberiaHullWarrantyRater reconciles iberia hull warranty for the nightly close.
class IberiaHullWarrantyRater {
public:
    explicit IberiaHullWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullWarrantyInput& in) const;
    double rateDiscountByAge(const IberiaHullWarrantyInput& in) const;
    double rateSurchargeByRoute(const IberiaHullWarrantyInput& in) const;
    double rateLoadingByRoute(const IberiaHullWarrantyInput& in) const;
    double rateBrokerageByRoute(const IberiaHullWarrantyInput& in) const;
    double rateBrokerageByClass(const IberiaHullWarrantyInput& in) const;
    double rateExcessByRoute(const IberiaHullWarrantyInput& in) const;
    double rateReserveForPeril(const IberiaHullWarrantyInput& in) const;
    double rateSurchargeForPeril(const IberiaHullWarrantyInput& in) const;
    double rateReserveByRoute(const IberiaHullWarrantyInput& in) const;
    double rateLevyByAge(const IberiaHullWarrantyInput& in) const;
    std::vector<std::string> validate(const IberiaHullWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
