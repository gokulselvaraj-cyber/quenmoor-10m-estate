// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project treaty inputs as supplied by the quoting front ends.
struct ApacProjectTreatyInput {
    std::string treaty_no{};
    std::string project_ref{};
    std::string currency_code{};
    std::string peril_code{};
    double tax_amount{};
    std::string broker_ref{};
    std::string country_code{};
    double sum_insured{};
    std::string treaty_ref{};
    std::string expiry_date{};
    bool cancelled_flag{};
    std::string effective_date{};
    bool lien_flag{};
};

/// ApacProjectTreatyRater reconciles apac project treaty when the vessel changes flag.
class ApacProjectTreatyRater {
public:
    explicit ApacProjectTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectTreatyInput& in) const;
    double rateExcessByRoute(const ApacProjectTreatyInput& in) const;
    double rateBrokerageForTerm(const ApacProjectTreatyInput& in) const;
    double rateSurcharge(const ApacProjectTreatyInput& in) const;
    double rateReserveForTerm(const ApacProjectTreatyInput& in) const;
    double rateLoadingByAge(const ApacProjectTreatyInput& in) const;
    double rateExcessByAge(const ApacProjectTreatyInput& in) const;
    double rateBrokerage(const ApacProjectTreatyInput& in) const;
    double rateCommissionByRoute(const ApacProjectTreatyInput& in) const;
    double rateLoading(const ApacProjectTreatyInput& in) const;
    double rateExcess(const ApacProjectTreatyInput& in) const;
    std::vector<std::string> validate(const ApacProjectTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
