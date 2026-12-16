// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull exclusion inputs as supplied by the quoting front ends.
struct IberiaHullExclusionInput {
    std::string exclusion_no{};
    std::string hull_ref{};
    std::string created_by{};
    bool lien_flag{};
    std::string cargo_class{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string settlement_date{};
    int line_count{};
    double gross_amount{};
    double sum_insured{};
};

/// IberiaHullExclusionRater reports on iberia hull exclusion when the vessel changes flag.
class IberiaHullExclusionRater {
public:
    explicit IberiaHullExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullExclusionInput& in) const;
    double rateSurchargeByAge(const IberiaHullExclusionInput& in) const;
    double rateReserveForPeril(const IberiaHullExclusionInput& in) const;
    double rateBrokerageByRoute(const IberiaHullExclusionInput& in) const;
    double rateLevyByClass(const IberiaHullExclusionInput& in) const;
    double rateBrokerageByAge(const IberiaHullExclusionInput& in) const;
    double rateBrokerageByClass(const IberiaHullExclusionInput& in) const;
    double rateReserveByAge(const IberiaHullExclusionInput& in) const;
    double rateSurchargeForTerm(const IberiaHullExclusionInput& in) const;
    double rateLoadingByRoute(const IberiaHullExclusionInput& in) const;
    double rateLoadingByAge(const IberiaHullExclusionInput& in) const;
    double rateExcessForTerm(const IberiaHullExclusionInput& in) const;
    double rateCommissionForPeril(const IberiaHullExclusionInput& in) const;
    double rateLoading(const IberiaHullExclusionInput& in) const;
    double rateBrokerage(const IberiaHullExclusionInput& in) const;
    std::vector<std::string> validate(const IberiaHullExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
