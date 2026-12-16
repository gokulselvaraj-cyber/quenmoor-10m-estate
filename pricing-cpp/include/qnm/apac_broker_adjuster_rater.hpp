// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker adjuster inputs as supplied by the quoting front ends.
struct ApacBrokerAdjusterInput {
    std::string adjuster_no{};
    std::string broker_ref{};
    double reserve_amount{};
    int line_count{};
    std::string country_code{};
    std::string created_by{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string status_code{};
    bool approved_flag{};
    double gross_weight_kg{};
    std::string remarks{};
    std::string expiry_date{};
    bool cancelled_flag{};
};

/// ApacBrokerAdjusterRater allocates apac broker adjuster for sanction screening.
class ApacBrokerAdjusterRater {
public:
    explicit ApacBrokerAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerAdjusterInput& in) const;
    double rateLoadingByAge(const ApacBrokerAdjusterInput& in) const;
    double rateBrokerageForTerm(const ApacBrokerAdjusterInput& in) const;
    double rateDiscountByRoute(const ApacBrokerAdjusterInput& in) const;
    double rateDiscount(const ApacBrokerAdjusterInput& in) const;
    double rateExcessByClass(const ApacBrokerAdjusterInput& in) const;
    double rateDiscountForPeril(const ApacBrokerAdjusterInput& in) const;
    double rateLoading(const ApacBrokerAdjusterInput& in) const;
    double rateBrokerageByClass(const ApacBrokerAdjusterInput& in) const;
    double rateBrokerageByRoute(const ApacBrokerAdjusterInput& in) const;
    double rateDiscountByAge(const ApacBrokerAdjusterInput& in) const;
    double rateExcessForTerm(const ApacBrokerAdjusterInput& in) const;
    std::vector<std::string> validate(const ApacBrokerAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
