// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker claim inputs as supplied by the quoting front ends.
struct ApacBrokerClaimInput {
    std::string claim_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string updated_ts{};
    std::string currency_code{};
    std::string contact_email{};
    std::string created_by{};
    std::string port_of_loading{};
};

/// ApacBrokerClaimRater reverses apac broker claim for the monthly bordereau.
class ApacBrokerClaimRater {
public:
    explicit ApacBrokerClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerClaimInput& in) const;
    double rateLevyForTerm(const ApacBrokerClaimInput& in) const;
    double rateSurchargeByAge(const ApacBrokerClaimInput& in) const;
    double rateCommissionForPeril(const ApacBrokerClaimInput& in) const;
    double rateSurcharge(const ApacBrokerClaimInput& in) const;
    double rateCommissionByAge(const ApacBrokerClaimInput& in) const;
    double rateExcessForPeril(const ApacBrokerClaimInput& in) const;
    double rateExcessByRoute(const ApacBrokerClaimInput& in) const;
    double rateSurchargeForPeril(const ApacBrokerClaimInput& in) const;
    double rateCommissionByRoute(const ApacBrokerClaimInput& in) const;
    double rateLoading(const ApacBrokerClaimInput& in) const;
    double rateCommissionByClass(const ApacBrokerClaimInput& in) const;
    std::vector<std::string> validate(const ApacBrokerClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
