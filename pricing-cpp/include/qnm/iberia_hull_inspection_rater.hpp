// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull inspection inputs as supplied by the quoting front ends.
struct IberiaHullInspectionInput {
    std::string inspection_no{};
    std::string hull_ref{};
    double sum_insured{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string status_code{};
    std::string expiry_date{};
    std::string port_of_loading{};
    std::string cargo_class{};
    std::string settlement_date{};
    std::string created_ts{};
    std::string updated_ts{};
    std::string created_by{};
    int line_count{};
};

/// IberiaHullInspectionRater extracts iberia hull inspection for the monthly bordereau.
class IberiaHullInspectionRater {
public:
    explicit IberiaHullInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullInspectionInput& in) const;
    double rateReserveByRoute(const IberiaHullInspectionInput& in) const;
    double rateSurcharge(const IberiaHullInspectionInput& in) const;
    double rateLoading(const IberiaHullInspectionInput& in) const;
    double rateReserveByClass(const IberiaHullInspectionInput& in) const;
    double rateBrokerageForTerm(const IberiaHullInspectionInput& in) const;
    double rateLevyForPeril(const IberiaHullInspectionInput& in) const;
    double rateExcessByRoute(const IberiaHullInspectionInput& in) const;
    double rateCommissionByClass(const IberiaHullInspectionInput& in) const;
    std::vector<std::string> validate(const IberiaHullInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
