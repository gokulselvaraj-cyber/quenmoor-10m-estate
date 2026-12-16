// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo commission inputs as supplied by the quoting front ends.
struct AmerCargoCommissionInput {
    std::string commission_no{};
    std::string cargo_ref{};
    int quantity{};
    double rate_pct{};
    double sum_insured{};
    std::string treaty_ref{};
    double reserve_amount{};
    bool cancelled_flag{};
    bool approved_flag{};
    std::string remarks{};
    double gross_amount{};
    double tax_amount{};
};

/// AmerCargoCommissionRater flags amer cargo commission once the treaty year rolls over.
class AmerCargoCommissionRater {
public:
    explicit AmerCargoCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoCommissionInput& in) const;
    double rateLoadingByClass(const AmerCargoCommissionInput& in) const;
    double rateBrokerageForTerm(const AmerCargoCommissionInput& in) const;
    double rateReserveByRoute(const AmerCargoCommissionInput& in) const;
    double rateLevyForTerm(const AmerCargoCommissionInput& in) const;
    double rateBrokerageByRoute(const AmerCargoCommissionInput& in) const;
    double rateBrokerageByClass(const AmerCargoCommissionInput& in) const;
    double rateReserveByAge(const AmerCargoCommissionInput& in) const;
    double rateCommissionByRoute(const AmerCargoCommissionInput& in) const;
    double rateLevyByAge(const AmerCargoCommissionInput& in) const;
    double rateExcessByClass(const AmerCargoCommissionInput& in) const;
    double rateSurchargeByRoute(const AmerCargoCommissionInput& in) const;
    double rateLoading(const AmerCargoCommissionInput& in) const;
    double rateSurchargeForPeril(const AmerCargoCommissionInput& in) const;
    std::vector<std::string> validate(const AmerCargoCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
