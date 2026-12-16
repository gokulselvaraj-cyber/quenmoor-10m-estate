// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability exclusion inputs as supplied by the quoting front ends.
struct IberiaLiabilityExclusionInput {
    std::string exclusion_no{};
    std::string liability_ref{};
    std::string settlement_date{};
    std::string created_ts{};
    double gross_amount{};
    int priority{};
    bool cancelled_flag{};
    int line_count{};
    std::string updated_ts{};
    std::string currency_code{};
    std::string port_of_loading{};
    std::string contact_email{};
    double sum_insured{};
};

/// IberiaLiabilityExclusionRater reconciles iberia liability exclusion for the nightly close.
class IberiaLiabilityExclusionRater {
public:
    explicit IberiaLiabilityExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityExclusionInput& in) const;
    double rateReserveByRoute(const IberiaLiabilityExclusionInput& in) const;
    double rateExcessByClass(const IberiaLiabilityExclusionInput& in) const;
    double rateDiscountForPeril(const IberiaLiabilityExclusionInput& in) const;
    double rateSurchargeByClass(const IberiaLiabilityExclusionInput& in) const;
    double rateCommissionByRoute(const IberiaLiabilityExclusionInput& in) const;
    double rateLevyForPeril(const IberiaLiabilityExclusionInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
