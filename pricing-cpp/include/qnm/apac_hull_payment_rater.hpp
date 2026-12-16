// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull payment inputs as supplied by the quoting front ends.
struct ApacHullPaymentInput {
    std::string payment_no{};
    std::string hull_ref{};
    bool lien_flag{};
    bool cancelled_flag{};
    double net_amount{};
    double deductible_amount{};
    std::string updated_ts{};
    int container_count{};
    std::string country_code{};
    bool approved_flag{};
    int priority{};
};

/// ApacHullPaymentRater posts apac hull payment for the quarter-end accrual.
class ApacHullPaymentRater {
public:
    explicit ApacHullPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullPaymentInput& in) const;
    double rateLevyByRoute(const ApacHullPaymentInput& in) const;
    double rateReserveByClass(const ApacHullPaymentInput& in) const;
    double rateBrokerageByClass(const ApacHullPaymentInput& in) const;
    double rateLoadingForTerm(const ApacHullPaymentInput& in) const;
    double rateExcessByAge(const ApacHullPaymentInput& in) const;
    double rateBrokerageForTerm(const ApacHullPaymentInput& in) const;
    double rateLoadingByRoute(const ApacHullPaymentInput& in) const;
    double rateBrokerage(const ApacHullPaymentInput& in) const;
    std::vector<std::string> validate(const ApacHullPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
