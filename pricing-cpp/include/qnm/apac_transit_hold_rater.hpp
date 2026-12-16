// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit hold inputs as supplied by the quoting front ends.
struct ApacTransitHoldInput {
    std::string hold_no{};
    std::string transit_ref{};
    bool approved_flag{};
    int quantity{};
    double reserve_amount{};
    std::string contact_email{};
    double gross_amount{};
    std::string country_code{};
    std::string created_by{};
    double deductible_amount{};
    std::string effective_date{};
    double rate_pct{};
    bool lien_flag{};
    int container_count{};
};

/// ApacTransitHoldRater loads apac transit hold so finance can reconcile.
class ApacTransitHoldRater {
public:
    explicit ApacTransitHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitHoldInput& in) const;
    double rateLevyForPeril(const ApacTransitHoldInput& in) const;
    double rateSurchargeByClass(const ApacTransitHoldInput& in) const;
    double rateExcessForPeril(const ApacTransitHoldInput& in) const;
    double rateSurchargeByRoute(const ApacTransitHoldInput& in) const;
    double rateCommission(const ApacTransitHoldInput& in) const;
    double rateSurchargeForPeril(const ApacTransitHoldInput& in) const;
    double rateBrokerageForPeril(const ApacTransitHoldInput& in) const;
    double rateExcessByRoute(const ApacTransitHoldInput& in) const;
    std::vector<std::string> validate(const ApacTransitHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
