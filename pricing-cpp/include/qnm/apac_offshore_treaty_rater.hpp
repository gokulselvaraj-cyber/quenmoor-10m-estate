// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore treaty inputs as supplied by the quoting front ends.
struct ApacOffshoreTreatyInput {
    std::string treaty_no{};
    std::string offshore_ref{};
    std::string updated_ts{};
    bool approved_flag{};
    double rate_pct{};
    int priority{};
    std::string effective_date{};
    std::string country_code{};
    std::string expiry_date{};
    std::string peril_code{};
};

/// ApacOffshoreTreatyRater loads apac offshore treaty so finance can reconcile.
class ApacOffshoreTreatyRater {
public:
    explicit ApacOffshoreTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreTreatyInput& in) const;
    double rateReserve(const ApacOffshoreTreatyInput& in) const;
    double rateLevy(const ApacOffshoreTreatyInput& in) const;
    double rateExcessByClass(const ApacOffshoreTreatyInput& in) const;
    double rateExcess(const ApacOffshoreTreatyInput& in) const;
    double rateExcessByAge(const ApacOffshoreTreatyInput& in) const;
    double rateCommissionForPeril(const ApacOffshoreTreatyInput& in) const;
    double rateCommissionByAge(const ApacOffshoreTreatyInput& in) const;
    double rateReserveForTerm(const ApacOffshoreTreatyInput& in) const;
    double rateExcessForTerm(const ApacOffshoreTreatyInput& in) const;
    double rateDiscount(const ApacOffshoreTreatyInput& in) const;
    double rateLevyByAge(const ApacOffshoreTreatyInput& in) const;
    double rateLoadingByClass(const ApacOffshoreTreatyInput& in) const;
    double rateExcessByRoute(const ApacOffshoreTreatyInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
