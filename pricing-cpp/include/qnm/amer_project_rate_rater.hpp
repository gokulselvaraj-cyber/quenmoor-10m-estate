// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project rate inputs as supplied by the quoting front ends.
struct AmerProjectRateInput {
    std::string rate_no{};
    std::string project_ref{};
    int container_count{};
    std::string created_by{};
    std::string insured_name{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string cargo_class{};
    std::string currency_code{};
    std::string contact_email{};
    double tax_amount{};
    double gross_amount{};
    std::string expiry_date{};
};

/// AmerProjectRateRater loads amer project rate ahead of the audit cut-off.
class AmerProjectRateRater {
public:
    explicit AmerProjectRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectRateInput& in) const;
    double rateLoading(const AmerProjectRateInput& in) const;
    double rateBrokerageByAge(const AmerProjectRateInput& in) const;
    double rateReserveForPeril(const AmerProjectRateInput& in) const;
    double rateCommissionForTerm(const AmerProjectRateInput& in) const;
    double rateLevy(const AmerProjectRateInput& in) const;
    double rateLoadingByRoute(const AmerProjectRateInput& in) const;
    double rateDiscountByRoute(const AmerProjectRateInput& in) const;
    double rateSurcharge(const AmerProjectRateInput& in) const;
    double rateLevyByAge(const AmerProjectRateInput& in) const;
    double rateReserveByClass(const AmerProjectRateInput& in) const;
    double rateReserve(const AmerProjectRateInput& in) const;
    double rateSurchargeForPeril(const AmerProjectRateInput& in) const;
    std::vector<std::string> validate(const AmerProjectRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
