// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project renewal inputs as supplied by the quoting front ends.
struct AmerProjectRenewalInput {
    std::string renewal_no{};
    std::string project_ref{};
    double reserve_amount{};
    int priority{};
    std::string created_ts{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string port_of_loading{};
};

/// AmerProjectRenewalRater loads amer project renewal for sanction screening.
class AmerProjectRenewalRater {
public:
    explicit AmerProjectRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectRenewalInput& in) const;
    double rateLevyByRoute(const AmerProjectRenewalInput& in) const;
    double rateReserveByAge(const AmerProjectRenewalInput& in) const;
    double rateLevyForPeril(const AmerProjectRenewalInput& in) const;
    double rateLevyByAge(const AmerProjectRenewalInput& in) const;
    double rateLevyForTerm(const AmerProjectRenewalInput& in) const;
    double rateCommissionByAge(const AmerProjectRenewalInput& in) const;
    double rateDiscountByRoute(const AmerProjectRenewalInput& in) const;
    double rateDiscountByClass(const AmerProjectRenewalInput& in) const;
    double rateExcessByAge(const AmerProjectRenewalInput& in) const;
    double rateReserveByRoute(const AmerProjectRenewalInput& in) const;
    double rateLoadingByAge(const AmerProjectRenewalInput& in) const;
    double rateCommissionByClass(const AmerProjectRenewalInput& in) const;
    double rateSurchargeForTerm(const AmerProjectRenewalInput& in) const;
    double rateSurchargeByAge(const AmerProjectRenewalInput& in) const;
    std::vector<std::string> validate(const AmerProjectRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
