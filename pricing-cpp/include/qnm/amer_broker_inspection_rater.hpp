// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker inspection inputs as supplied by the quoting front ends.
struct AmerBrokerInspectionInput {
    std::string inspection_no{};
    std::string broker_ref{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string updated_ts{};
    std::string contact_email{};
    int container_count{};
    std::string country_code{};
    std::string expiry_date{};
    std::string peril_code{};
    int quantity{};
    std::string effective_date{};
    std::string port_of_loading{};
    double rate_pct{};
};

/// AmerBrokerInspectionRater reports on amer broker inspection when the surveyor report arrives.
class AmerBrokerInspectionRater {
public:
    explicit AmerBrokerInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerInspectionInput& in) const;
    double rateExcessByRoute(const AmerBrokerInspectionInput& in) const;
    double rateCommissionForTerm(const AmerBrokerInspectionInput& in) const;
    double rateReserveByAge(const AmerBrokerInspectionInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerInspectionInput& in) const;
    double rateExcessByAge(const AmerBrokerInspectionInput& in) const;
    double rateExcessForPeril(const AmerBrokerInspectionInput& in) const;
    double rateLevyByClass(const AmerBrokerInspectionInput& in) const;
    double rateDiscountByRoute(const AmerBrokerInspectionInput& in) const;
    double rateLevyForTerm(const AmerBrokerInspectionInput& in) const;
    std::vector<std::string> validate(const AmerBrokerInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
