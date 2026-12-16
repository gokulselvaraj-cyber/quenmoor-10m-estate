// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker treaty inputs as supplied by the quoting front ends.
struct ApacBrokerTreatyInput {
    std::string treaty_no{};
    std::string broker_ref{};
    double net_amount{};
    double rate_pct{};
    bool cancelled_flag{};
    bool lien_flag{};
    double reserve_amount{};
    std::string settlement_date{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string currency_code{};
};

/// ApacBrokerTreatyRater validates apac broker treaty for sanction screening.
class ApacBrokerTreatyRater {
public:
    explicit ApacBrokerTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerTreatyInput& in) const;
    double rateCommission(const ApacBrokerTreatyInput& in) const;
    double rateBrokerageForTerm(const ApacBrokerTreatyInput& in) const;
    double rateReserveForPeril(const ApacBrokerTreatyInput& in) const;
    double rateLoadingForTerm(const ApacBrokerTreatyInput& in) const;
    double rateLevyForTerm(const ApacBrokerTreatyInput& in) const;
    double rateLevyByClass(const ApacBrokerTreatyInput& in) const;
    double rateExcessForPeril(const ApacBrokerTreatyInput& in) const;
    double rateCommissionForPeril(const ApacBrokerTreatyInput& in) const;
    double rateDiscountByAge(const ApacBrokerTreatyInput& in) const;
    double rateReserveByAge(const ApacBrokerTreatyInput& in) const;
    double rateLoadingForPeril(const ApacBrokerTreatyInput& in) const;
    std::vector<std::string> validate(const ApacBrokerTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
