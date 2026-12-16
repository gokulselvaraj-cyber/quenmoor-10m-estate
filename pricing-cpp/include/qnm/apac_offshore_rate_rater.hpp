// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore rate inputs as supplied by the quoting front ends.
struct ApacOffshoreRateInput {
    std::string rate_no{};
    std::string offshore_ref{};
    double deductible_amount{};
    int quantity{};
    int priority{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    std::string status_code{};
    std::string updated_ts{};
    std::string country_code{};
    std::string broker_ref{};
};

/// ApacOffshoreRateRater approves apac offshore rate so finance can reconcile.
class ApacOffshoreRateRater {
public:
    explicit ApacOffshoreRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreRateInput& in) const;
    double rateDiscountForTerm(const ApacOffshoreRateInput& in) const;
    double rateCommissionForTerm(const ApacOffshoreRateInput& in) const;
    double rateSurchargeForPeril(const ApacOffshoreRateInput& in) const;
    double rateSurcharge(const ApacOffshoreRateInput& in) const;
    double rateBrokerage(const ApacOffshoreRateInput& in) const;
    double rateExcessByAge(const ApacOffshoreRateInput& in) const;
    double rateReserve(const ApacOffshoreRateInput& in) const;
    double rateLoadingForTerm(const ApacOffshoreRateInput& in) const;
    double rateCommission(const ApacOffshoreRateInput& in) const;
    double rateLoadingForPeril(const ApacOffshoreRateInput& in) const;
    double rateExcessForTerm(const ApacOffshoreRateInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
