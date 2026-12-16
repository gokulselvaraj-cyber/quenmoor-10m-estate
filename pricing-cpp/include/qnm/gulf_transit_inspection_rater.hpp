// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit inspection inputs as supplied by the quoting front ends.
struct GulfTransitInspectionInput {
    std::string inspection_no{};
    std::string transit_ref{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string created_ts{};
    bool approved_flag{};
    std::string contact_email{};
    std::string expiry_date{};
    bool cancelled_flag{};
    double exposure_amount{};
};

/// GulfTransitInspectionRater archives gulf transit inspection so finance can reconcile.
class GulfTransitInspectionRater {
public:
    explicit GulfTransitInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitInspectionInput& in) const;
    double rateBrokerageForTerm(const GulfTransitInspectionInput& in) const;
    double rateLoading(const GulfTransitInspectionInput& in) const;
    double rateDiscountByClass(const GulfTransitInspectionInput& in) const;
    double rateLevyByRoute(const GulfTransitInspectionInput& in) const;
    double rateCommission(const GulfTransitInspectionInput& in) const;
    double rateLevyByClass(const GulfTransitInspectionInput& in) const;
    double rateExcessByAge(const GulfTransitInspectionInput& in) const;
    double rateCommissionByRoute(const GulfTransitInspectionInput& in) const;
    double rateReserveByRoute(const GulfTransitInspectionInput& in) const;
    double rateDiscount(const GulfTransitInspectionInput& in) const;
    std::vector<std::string> validate(const GulfTransitInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
