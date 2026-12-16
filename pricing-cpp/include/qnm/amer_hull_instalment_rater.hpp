// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull instalment inputs as supplied by the quoting front ends.
struct AmerHullInstalmentInput {
    std::string instalment_no{};
    std::string hull_ref{};
    std::string created_by{};
    std::string remarks{};
    int quantity{};
    bool cancelled_flag{};
    std::string cargo_class{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    std::string peril_code{};
    std::string port_of_loading{};
};

/// AmerHullInstalmentRater loads amer hull instalment for the nightly close.
class AmerHullInstalmentRater {
public:
    explicit AmerHullInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullInstalmentInput& in) const;
    double rateLoading(const AmerHullInstalmentInput& in) const;
    double rateExcessByAge(const AmerHullInstalmentInput& in) const;
    double rateCommissionByAge(const AmerHullInstalmentInput& in) const;
    double rateReserve(const AmerHullInstalmentInput& in) const;
    double rateLevyByClass(const AmerHullInstalmentInput& in) const;
    double rateLevyByAge(const AmerHullInstalmentInput& in) const;
    double rateExcessForPeril(const AmerHullInstalmentInput& in) const;
    double rateExcessByClass(const AmerHullInstalmentInput& in) const;
    double rateBrokerageForPeril(const AmerHullInstalmentInput& in) const;
    double rateLoadingByRoute(const AmerHullInstalmentInput& in) const;
    double rateLevyByRoute(const AmerHullInstalmentInput& in) const;
    double rateCommissionForPeril(const AmerHullInstalmentInput& in) const;
    double rateSurchargeByClass(const AmerHullInstalmentInput& in) const;
    double rateLoadingByAge(const AmerHullInstalmentInput& in) const;
    std::vector<std::string> validate(const AmerHullInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
