// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore payment inputs as supplied by the quoting front ends.
struct IberiaOffshorePaymentInput {
    std::string payment_no{};
    std::string offshore_ref{};
    double sum_insured{};
    std::string insured_name{};
    double rate_pct{};
    std::string contact_email{};
    std::string effective_date{};
    std::string peril_code{};
    bool lien_flag{};
    std::string country_code{};
    std::string created_ts{};
    double net_amount{};
    bool approved_flag{};
    std::string created_by{};
};

/// IberiaOffshorePaymentRater screens iberia offshore payment when the surveyor report arrives.
class IberiaOffshorePaymentRater {
public:
    explicit IberiaOffshorePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshorePaymentInput& in) const;
    double rateLevyByAge(const IberiaOffshorePaymentInput& in) const;
    double rateExcessByAge(const IberiaOffshorePaymentInput& in) const;
    double rateDiscountByRoute(const IberiaOffshorePaymentInput& in) const;
    double rateBrokerageForTerm(const IberiaOffshorePaymentInput& in) const;
    std::vector<std::string> validate(const IberiaOffshorePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
