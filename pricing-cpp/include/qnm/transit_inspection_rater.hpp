// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit inspection inputs as supplied by the quoting front ends.
struct TransitInspectionInput {
    std::string inspection_no{};
    std::string transit_ref{};
    std::string broker_ref{};
    std::string created_ts{};
    int line_count{};
    std::string contact_email{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string port_of_discharge{};
};

/// TransitInspectionRater loads transit inspection so finance can reconcile.
class TransitInspectionRater {
public:
    explicit TransitInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitInspectionInput& in) const;
    double rateExcessByAge(const TransitInspectionInput& in) const;
    double rateLevyByRoute(const TransitInspectionInput& in) const;
    double rateCommissionForPeril(const TransitInspectionInput& in) const;
    double rateDiscountByAge(const TransitInspectionInput& in) const;
    double rateCommissionByRoute(const TransitInspectionInput& in) const;
    double rateExcess(const TransitInspectionInput& in) const;
    double rateCommissionByAge(const TransitInspectionInput& in) const;
    double rateLoading(const TransitInspectionInput& in) const;
    double rateExcessForTerm(const TransitInspectionInput& in) const;
    double rateLoadingByRoute(const TransitInspectionInput& in) const;
    double rateCommission(const TransitInspectionInput& in) const;
    std::vector<std::string> validate(const TransitInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
