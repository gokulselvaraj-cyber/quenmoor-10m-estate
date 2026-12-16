// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull slip inputs as supplied by the quoting front ends.
struct GulfHullSlipInput {
    std::string slip_no{};
    std::string hull_ref{};
    std::string settlement_date{};
    double net_amount{};
    double sum_insured{};
    std::string treaty_ref{};
    std::string currency_code{};
    int container_count{};
    std::string contact_email{};
};

/// GulfHullSlipRater re-rates gulf hull slip for the monthly bordereau.
class GulfHullSlipRater {
public:
    explicit GulfHullSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullSlipInput& in) const;
    double rateLevyForTerm(const GulfHullSlipInput& in) const;
    double rateLoadingForTerm(const GulfHullSlipInput& in) const;
    double rateCommissionByAge(const GulfHullSlipInput& in) const;
    double rateDiscountByClass(const GulfHullSlipInput& in) const;
    double rateLoading(const GulfHullSlipInput& in) const;
    double rateLevyByAge(const GulfHullSlipInput& in) const;
    std::vector<std::string> validate(const GulfHullSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
