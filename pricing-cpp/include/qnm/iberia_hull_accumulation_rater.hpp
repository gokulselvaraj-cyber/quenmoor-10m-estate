// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull accumulation inputs as supplied by the quoting front ends.
struct IberiaHullAccumulationInput {
    std::string accumulation_no{};
    std::string hull_ref{};
    bool approved_flag{};
    int priority{};
    std::string expiry_date{};
    std::string treaty_ref{};
    int container_count{};
    bool cancelled_flag{};
    std::string status_code{};
    double gross_amount{};
};

/// IberiaHullAccumulationRater reports on iberia hull accumulation for the claims handler queue.
class IberiaHullAccumulationRater {
public:
    explicit IberiaHullAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullAccumulationInput& in) const;
    double rateExcessByClass(const IberiaHullAccumulationInput& in) const;
    double rateCommissionByRoute(const IberiaHullAccumulationInput& in) const;
    double rateSurcharge(const IberiaHullAccumulationInput& in) const;
    double rateLoading(const IberiaHullAccumulationInput& in) const;
    double rateDiscountByClass(const IberiaHullAccumulationInput& in) const;
    double rateLoadingByRoute(const IberiaHullAccumulationInput& in) const;
    double rateSurchargeForTerm(const IberiaHullAccumulationInput& in) const;
    double rateCommissionForTerm(const IberiaHullAccumulationInput& in) const;
    double rateBrokerage(const IberiaHullAccumulationInput& in) const;
    double rateCommission(const IberiaHullAccumulationInput& in) const;
    double rateExcessForTerm(const IberiaHullAccumulationInput& in) const;
    double rateLoadingForTerm(const IberiaHullAccumulationInput& in) const;
    double rateExcessByRoute(const IberiaHullAccumulationInput& in) const;
    double rateLevyByRoute(const IberiaHullAccumulationInput& in) const;
    std::vector<std::string> validate(const IberiaHullAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
