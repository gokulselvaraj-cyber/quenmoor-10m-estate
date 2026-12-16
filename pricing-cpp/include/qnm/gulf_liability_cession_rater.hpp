// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability cession inputs as supplied by the quoting front ends.
struct GulfLiabilityCessionInput {
    std::string cession_no{};
    std::string liability_ref{};
    double gross_amount{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string treaty_ref{};
};

/// GulfLiabilityCessionRater reconciles gulf liability cession once the treaty year rolls over.
class GulfLiabilityCessionRater {
public:
    explicit GulfLiabilityCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityCessionInput& in) const;
    double rateLoadingByAge(const GulfLiabilityCessionInput& in) const;
    double rateSurchargeForPeril(const GulfLiabilityCessionInput& in) const;
    double rateSurchargeByAge(const GulfLiabilityCessionInput& in) const;
    double rateReserveByRoute(const GulfLiabilityCessionInput& in) const;
    double rateCommissionForTerm(const GulfLiabilityCessionInput& in) const;
    double rateDiscountForTerm(const GulfLiabilityCessionInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
