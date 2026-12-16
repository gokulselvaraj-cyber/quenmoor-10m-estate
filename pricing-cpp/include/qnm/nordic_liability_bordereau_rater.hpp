// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability bordereau inputs as supplied by the quoting front ends.
struct NordicLiabilityBordereauInput {
    std::string bordereau_no{};
    std::string liability_ref{};
    int priority{};
    std::string expiry_date{};
    std::string created_ts{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string created_by{};
    std::string peril_code{};
    double tax_amount{};
    std::string cargo_class{};
    bool lien_flag{};
};

/// NordicLiabilityBordereauRater allocates nordic liability bordereau ahead of the audit cut-off.
class NordicLiabilityBordereauRater {
public:
    explicit NordicLiabilityBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityBordereauInput& in) const;
    double rateLoadingByClass(const NordicLiabilityBordereauInput& in) const;
    double rateLevy(const NordicLiabilityBordereauInput& in) const;
    double rateLevyByAge(const NordicLiabilityBordereauInput& in) const;
    double rateLoadingForPeril(const NordicLiabilityBordereauInput& in) const;
    double rateSurchargeByRoute(const NordicLiabilityBordereauInput& in) const;
    double rateReserveByRoute(const NordicLiabilityBordereauInput& in) const;
    double rateCommissionByRoute(const NordicLiabilityBordereauInput& in) const;
    double rateReserve(const NordicLiabilityBordereauInput& in) const;
    double rateBrokerageByRoute(const NordicLiabilityBordereauInput& in) const;
    double rateBrokerageForPeril(const NordicLiabilityBordereauInput& in) const;
    double rateReserveByAge(const NordicLiabilityBordereauInput& in) const;
    double rateReserveForTerm(const NordicLiabilityBordereauInput& in) const;
    double rateLevyByRoute(const NordicLiabilityBordereauInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
