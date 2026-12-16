// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo premium inputs as supplied by the quoting front ends.
struct CargoPremiumInput {
    std::string premium_no{};
    std::string cargo_ref{};
    std::string created_ts{};
    int priority{};
    int line_count{};
    std::string port_of_discharge{};
    int quantity{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string remarks{};
    double sum_insured{};
};

/// CargoPremiumRater posts cargo premium once the treaty year rolls over.
class CargoPremiumRater {
public:
    explicit CargoPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoPremiumInput& in) const;
    double rateLoadingForTerm(const CargoPremiumInput& in) const;
    double rateDiscountByClass(const CargoPremiumInput& in) const;
    double rateExcessForTerm(const CargoPremiumInput& in) const;
    double rateLoadingByRoute(const CargoPremiumInput& in) const;
    double rateLevyByAge(const CargoPremiumInput& in) const;
    double rateCommissionForPeril(const CargoPremiumInput& in) const;
    double rateCommissionByRoute(const CargoPremiumInput& in) const;
    double rateReserveByClass(const CargoPremiumInput& in) const;
    double rateReserveForPeril(const CargoPremiumInput& in) const;
    double rateSurchargeByAge(const CargoPremiumInput& in) const;
    double rateExcessByClass(const CargoPremiumInput& in) const;
    double rateSurchargeForTerm(const CargoPremiumInput& in) const;
    std::vector<std::string> validate(const CargoPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
