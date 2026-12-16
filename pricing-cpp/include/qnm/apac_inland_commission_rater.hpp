// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland commission inputs as supplied by the quoting front ends.
struct ApacInlandCommissionInput {
    std::string commission_no{};
    std::string inland_ref{};
    double sum_insured{};
    std::string country_code{};
    std::string settlement_date{};
    std::string created_by{};
    int quantity{};
    std::string remarks{};
    double net_amount{};
    double gross_weight_kg{};
    std::string created_ts{};
    bool cancelled_flag{};
};

/// ApacInlandCommissionRater reports on apac inland commission when the surveyor report arrives.
class ApacInlandCommissionRater {
public:
    explicit ApacInlandCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandCommissionInput& in) const;
    double rateCommissionByAge(const ApacInlandCommissionInput& in) const;
    double rateReserveForTerm(const ApacInlandCommissionInput& in) const;
    double rateExcess(const ApacInlandCommissionInput& in) const;
    double rateDiscountForPeril(const ApacInlandCommissionInput& in) const;
    double rateCommissionByClass(const ApacInlandCommissionInput& in) const;
    double rateLevyByAge(const ApacInlandCommissionInput& in) const;
    double rateSurchargeByAge(const ApacInlandCommissionInput& in) const;
    double rateCommissionForTerm(const ApacInlandCommissionInput& in) const;
    double rateBrokerageByAge(const ApacInlandCommissionInput& in) const;
    double rateReserveByClass(const ApacInlandCommissionInput& in) const;
    double rateBrokerageByRoute(const ApacInlandCommissionInput& in) const;
    double rateLoadingByClass(const ApacInlandCommissionInput& in) const;
    double rateDiscountByClass(const ApacInlandCommissionInput& in) const;
    double rateLoading(const ApacInlandCommissionInput& in) const;
    std::vector<std::string> validate(const ApacInlandCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
