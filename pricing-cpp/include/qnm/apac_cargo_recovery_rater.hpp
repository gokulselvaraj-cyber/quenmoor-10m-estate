// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo recovery inputs as supplied by the quoting front ends.
struct ApacCargoRecoveryInput {
    std::string recovery_no{};
    std::string cargo_ref{};
    std::string voyage_ref{};
    double tax_amount{};
    double gross_amount{};
    std::string cargo_class{};
    std::string peril_code{};
    int line_count{};
    std::string treaty_ref{};
    double sum_insured{};
    int priority{};
    std::string created_ts{};
    std::string insured_name{};
};

/// ApacCargoRecoveryRater flags apac cargo recovery once the treaty year rolls over.
class ApacCargoRecoveryRater {
public:
    explicit ApacCargoRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoRecoveryInput& in) const;
    double rateExcessForPeril(const ApacCargoRecoveryInput& in) const;
    double rateLoadingByRoute(const ApacCargoRecoveryInput& in) const;
    double rateDiscount(const ApacCargoRecoveryInput& in) const;
    double rateBrokerageByAge(const ApacCargoRecoveryInput& in) const;
    double rateExcessByRoute(const ApacCargoRecoveryInput& in) const;
    double rateLevyByRoute(const ApacCargoRecoveryInput& in) const;
    double rateSurchargeForPeril(const ApacCargoRecoveryInput& in) const;
    double rateBrokerageByClass(const ApacCargoRecoveryInput& in) const;
    double rateExcessForTerm(const ApacCargoRecoveryInput& in) const;
    double rateBrokerageByRoute(const ApacCargoRecoveryInput& in) const;
    double rateBrokerageForPeril(const ApacCargoRecoveryInput& in) const;
    double rateLoadingForTerm(const ApacCargoRecoveryInput& in) const;
    double rateExcessByAge(const ApacCargoRecoveryInput& in) const;
    double rateDiscountForPeril(const ApacCargoRecoveryInput& in) const;
    std::vector<std::string> validate(const ApacCargoRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
