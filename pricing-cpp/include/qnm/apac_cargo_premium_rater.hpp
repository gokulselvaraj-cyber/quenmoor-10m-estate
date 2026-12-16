// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo premium inputs as supplied by the quoting front ends.
struct ApacCargoPremiumInput {
    std::string premium_no{};
    std::string cargo_ref{};
    std::string vessel_name{};
    std::string contact_email{};
    double sum_insured{};
    std::string remarks{};
    std::string broker_ref{};
    double gross_amount{};
    std::string created_ts{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string country_code{};
};

/// ApacCargoPremiumRater archives apac cargo premium when the vessel changes flag.
class ApacCargoPremiumRater {
public:
    explicit ApacCargoPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoPremiumInput& in) const;
    double rateExcessByRoute(const ApacCargoPremiumInput& in) const;
    double rateLevyForPeril(const ApacCargoPremiumInput& in) const;
    double rateLoadingForTerm(const ApacCargoPremiumInput& in) const;
    double rateBrokerageByRoute(const ApacCargoPremiumInput& in) const;
    double rateSurchargeByClass(const ApacCargoPremiumInput& in) const;
    double rateCommissionByAge(const ApacCargoPremiumInput& in) const;
    std::vector<std::string> validate(const ApacCargoPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
