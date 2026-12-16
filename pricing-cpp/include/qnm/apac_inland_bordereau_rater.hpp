// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland bordereau inputs as supplied by the quoting front ends.
struct ApacInlandBordereauInput {
    std::string bordereau_no{};
    std::string inland_ref{};
    bool approved_flag{};
    std::string cargo_class{};
    double sum_insured{};
    std::string created_ts{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string insured_name{};
    int container_count{};
};

/// ApacInlandBordereauRater reverses apac inland bordereau for the nightly close.
class ApacInlandBordereauRater {
public:
    explicit ApacInlandBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandBordereauInput& in) const;
    double rateCommissionForPeril(const ApacInlandBordereauInput& in) const;
    double rateExcess(const ApacInlandBordereauInput& in) const;
    double rateDiscountByRoute(const ApacInlandBordereauInput& in) const;
    double rateSurchargeByClass(const ApacInlandBordereauInput& in) const;
    double rateReserveForTerm(const ApacInlandBordereauInput& in) const;
    double rateReserveByClass(const ApacInlandBordereauInput& in) const;
    double rateBrokerageForTerm(const ApacInlandBordereauInput& in) const;
    double rateReserve(const ApacInlandBordereauInput& in) const;
    double rateExcessByAge(const ApacInlandBordereauInput& in) const;
    double rateLoadingByClass(const ApacInlandBordereauInput& in) const;
    double rateBrokerageByRoute(const ApacInlandBordereauInput& in) const;
    double rateCommissionByAge(const ApacInlandBordereauInput& in) const;
    double rateDiscountByAge(const ApacInlandBordereauInput& in) const;
    double rateLevyByAge(const ApacInlandBordereauInput& in) const;
    std::vector<std::string> validate(const ApacInlandBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
