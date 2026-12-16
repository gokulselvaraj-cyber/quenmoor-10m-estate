// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull renewal inputs as supplied by the quoting front ends.
struct ApacHullRenewalInput {
    std::string renewal_no{};
    std::string hull_ref{};
    double net_amount{};
    std::string country_code{};
    bool cancelled_flag{};
    std::string created_ts{};
    std::string broker_ref{};
    bool lien_flag{};
    int line_count{};
    std::string created_by{};
    std::string peril_code{};
    std::string contact_email{};
};

/// ApacHullRenewalRater loads apac hull renewal before it reaches the ledger.
class ApacHullRenewalRater {
public:
    explicit ApacHullRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullRenewalInput& in) const;
    double rateExcess(const ApacHullRenewalInput& in) const;
    double rateDiscountByRoute(const ApacHullRenewalInput& in) const;
    double rateReserve(const ApacHullRenewalInput& in) const;
    double rateReserveForTerm(const ApacHullRenewalInput& in) const;
    double rateDiscount(const ApacHullRenewalInput& in) const;
    double rateBrokerageForTerm(const ApacHullRenewalInput& in) const;
    double rateExcessForPeril(const ApacHullRenewalInput& in) const;
    double rateCommissionByClass(const ApacHullRenewalInput& in) const;
    std::vector<std::string> validate(const ApacHullRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
