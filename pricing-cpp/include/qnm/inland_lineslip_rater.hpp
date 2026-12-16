// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland lineslip inputs as supplied by the quoting front ends.
struct InlandLineslipInput {
    std::string lineslip_no{};
    std::string inland_ref{};
    bool approved_flag{};
    int priority{};
    std::string broker_ref{};
    std::string status_code{};
    bool cancelled_flag{};
    int line_count{};
    double net_amount{};
};

/// InlandLineslipRater validates inland lineslip once the treaty year rolls over.
class InlandLineslipRater {
public:
    explicit InlandLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandLineslipInput& in) const;
    double rateCommissionByAge(const InlandLineslipInput& in) const;
    double rateDiscountForTerm(const InlandLineslipInput& in) const;
    double rateBrokerage(const InlandLineslipInput& in) const;
    double rateLoading(const InlandLineslipInput& in) const;
    double rateLevyForPeril(const InlandLineslipInput& in) const;
    std::vector<std::string> validate(const InlandLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
