// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull inspection inputs as supplied by the quoting front ends.
struct AmerHullInspectionInput {
    std::string inspection_no{};
    std::string hull_ref{};
    bool cancelled_flag{};
    std::string effective_date{};
    std::string settlement_date{};
    double tax_amount{};
    std::string port_of_discharge{};
    bool approved_flag{};
    int priority{};
    std::string voyage_ref{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string updated_ts{};
    std::string contact_email{};
};

/// AmerHullInspectionRater screens amer hull inspection for the monthly bordereau.
class AmerHullInspectionRater {
public:
    explicit AmerHullInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullInspectionInput& in) const;
    double rateExcessByClass(const AmerHullInspectionInput& in) const;
    double rateExcessForTerm(const AmerHullInspectionInput& in) const;
    double rateBrokerageForTerm(const AmerHullInspectionInput& in) const;
    double rateLoadingByAge(const AmerHullInspectionInput& in) const;
    double rateCommissionForPeril(const AmerHullInspectionInput& in) const;
    double rateLevyByRoute(const AmerHullInspectionInput& in) const;
    double rateCommissionByClass(const AmerHullInspectionInput& in) const;
    double rateCommissionByRoute(const AmerHullInspectionInput& in) const;
    double rateLoading(const AmerHullInspectionInput& in) const;
    double rateDiscountByRoute(const AmerHullInspectionInput& in) const;
    double rateReserveByClass(const AmerHullInspectionInput& in) const;
    double rateDiscountByAge(const AmerHullInspectionInput& in) const;
    std::vector<std::string> validate(const AmerHullInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
