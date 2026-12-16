// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project premium inputs as supplied by the quoting front ends.
struct AmerProjectPremiumInput {
    std::string premium_no{};
    std::string project_ref{};
    std::string status_code{};
    double gross_amount{};
    std::string insured_name{};
    std::string cargo_class{};
    double tax_amount{};
    bool approved_flag{};
    std::string created_by{};
};

/// AmerProjectPremiumRater screens amer project premium once the treaty year rolls over.
class AmerProjectPremiumRater {
public:
    explicit AmerProjectPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectPremiumInput& in) const;
    double rateSurcharge(const AmerProjectPremiumInput& in) const;
    double rateLoadingForTerm(const AmerProjectPremiumInput& in) const;
    double rateLoading(const AmerProjectPremiumInput& in) const;
    double rateReserve(const AmerProjectPremiumInput& in) const;
    double rateCommissionByRoute(const AmerProjectPremiumInput& in) const;
    double rateSurchargeByAge(const AmerProjectPremiumInput& in) const;
    double rateSurchargeForTerm(const AmerProjectPremiumInput& in) const;
    double rateLoadingByClass(const AmerProjectPremiumInput& in) const;
    double rateBrokerageForTerm(const AmerProjectPremiumInput& in) const;
    double rateLoadingByRoute(const AmerProjectPremiumInput& in) const;
    double rateCommissionForPeril(const AmerProjectPremiumInput& in) const;
    std::vector<std::string> validate(const AmerProjectPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
