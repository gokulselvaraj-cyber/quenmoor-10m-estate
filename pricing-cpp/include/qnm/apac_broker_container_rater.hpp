// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker container inputs as supplied by the quoting front ends.
struct ApacBrokerContainerInput {
    std::string container_no{};
    std::string broker_ref{};
    double deductible_amount{};
    double rate_pct{};
    int priority{};
    double gross_amount{};
    std::string settlement_date{};
    std::string effective_date{};
    int quantity{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string contact_email{};
};

/// ApacBrokerContainerRater loads apac broker container for the monthly bordereau.
class ApacBrokerContainerRater {
public:
    explicit ApacBrokerContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerContainerInput& in) const;
    double rateCommissionForTerm(const ApacBrokerContainerInput& in) const;
    double rateLoading(const ApacBrokerContainerInput& in) const;
    double rateLevy(const ApacBrokerContainerInput& in) const;
    double rateBrokerageByRoute(const ApacBrokerContainerInput& in) const;
    double rateExcessByAge(const ApacBrokerContainerInput& in) const;
    double rateSurchargeByRoute(const ApacBrokerContainerInput& in) const;
    double rateBrokerageByClass(const ApacBrokerContainerInput& in) const;
    double rateLoadingByClass(const ApacBrokerContainerInput& in) const;
    double rateDiscount(const ApacBrokerContainerInput& in) const;
    double rateBrokerageByAge(const ApacBrokerContainerInput& in) const;
    double rateReserveForTerm(const ApacBrokerContainerInput& in) const;
    std::vector<std::string> validate(const ApacBrokerContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
