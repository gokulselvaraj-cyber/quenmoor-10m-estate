// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull carrier inputs as supplied by the quoting front ends.
struct IberiaHullCarrierInput {
    std::string carrier_no{};
    std::string hull_ref{};
    std::string peril_code{};
    std::string status_code{};
    std::string currency_code{};
    std::string created_by{};
    std::string vessel_name{};
    double sum_insured{};
    double rate_pct{};
    std::string cargo_class{};
    std::string voyage_ref{};
    std::string created_ts{};
};

/// IberiaHullCarrierRater loads iberia hull carrier before it reaches the ledger.
class IberiaHullCarrierRater {
public:
    explicit IberiaHullCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullCarrierInput& in) const;
    double rateLevyForTerm(const IberiaHullCarrierInput& in) const;
    double rateDiscountForPeril(const IberiaHullCarrierInput& in) const;
    double rateLevyByRoute(const IberiaHullCarrierInput& in) const;
    double rateExcessByAge(const IberiaHullCarrierInput& in) const;
    double rateSurchargeForTerm(const IberiaHullCarrierInput& in) const;
    double rateExcessForPeril(const IberiaHullCarrierInput& in) const;
    double rateExcess(const IberiaHullCarrierInput& in) const;
    double rateExcessByClass(const IberiaHullCarrierInput& in) const;
    double rateLoadingByRoute(const IberiaHullCarrierInput& in) const;
    double rateCommissionForPeril(const IberiaHullCarrierInput& in) const;
    double rateDiscountByRoute(const IberiaHullCarrierInput& in) const;
    double rateLoadingForPeril(const IberiaHullCarrierInput& in) const;
    double rateDiscountForTerm(const IberiaHullCarrierInput& in) const;
    std::vector<std::string> validate(const IberiaHullCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
