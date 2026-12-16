// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull carrier inputs as supplied by the quoting front ends.
struct ApacHullCarrierInput {
    std::string carrier_no{};
    std::string hull_ref{};
    std::string country_code{};
    std::string status_code{};
    std::string created_by{};
    std::string cargo_class{};
    std::string peril_code{};
    double gross_weight_kg{};
    bool lien_flag{};
    int container_count{};
    std::string effective_date{};
    std::string vessel_name{};
    int priority{};
    std::string insured_name{};
};

/// ApacHullCarrierRater reconciles apac hull carrier for the nightly close.
class ApacHullCarrierRater {
public:
    explicit ApacHullCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullCarrierInput& in) const;
    double rateDiscount(const ApacHullCarrierInput& in) const;
    double rateExcessByClass(const ApacHullCarrierInput& in) const;
    double rateExcessForPeril(const ApacHullCarrierInput& in) const;
    double rateSurchargeByClass(const ApacHullCarrierInput& in) const;
    double rateBrokerageForPeril(const ApacHullCarrierInput& in) const;
    double rateLoadingForPeril(const ApacHullCarrierInput& in) const;
    double rateLevyByClass(const ApacHullCarrierInput& in) const;
    double rateDiscountForTerm(const ApacHullCarrierInput& in) const;
    double rateDiscountByRoute(const ApacHullCarrierInput& in) const;
    std::vector<std::string> validate(const ApacHullCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
