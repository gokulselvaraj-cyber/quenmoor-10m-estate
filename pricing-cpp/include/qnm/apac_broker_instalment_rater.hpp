// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker instalment inputs as supplied by the quoting front ends.
struct ApacBrokerInstalmentInput {
    std::string instalment_no{};
    std::string broker_ref{};
    double gross_amount{};
    std::string port_of_discharge{};
    std::string created_by{};
    bool cancelled_flag{};
    double rate_pct{};
    std::string expiry_date{};
    std::string currency_code{};
    std::string remarks{};
    std::string cargo_class{};
    double tax_amount{};
    int container_count{};
    std::string port_of_loading{};
};

/// ApacBrokerInstalmentRater allocates apac broker instalment when the vessel changes flag.
class ApacBrokerInstalmentRater {
public:
    explicit ApacBrokerInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerInstalmentInput& in) const;
    double rateDiscountForTerm(const ApacBrokerInstalmentInput& in) const;
    double rateLevy(const ApacBrokerInstalmentInput& in) const;
    double rateDiscount(const ApacBrokerInstalmentInput& in) const;
    double rateLoadingByClass(const ApacBrokerInstalmentInput& in) const;
    double rateExcessByAge(const ApacBrokerInstalmentInput& in) const;
    double rateLevyByAge(const ApacBrokerInstalmentInput& in) const;
    double rateCommissionForPeril(const ApacBrokerInstalmentInput& in) const;
    double rateSurchargeForTerm(const ApacBrokerInstalmentInput& in) const;
    double rateLoadingForPeril(const ApacBrokerInstalmentInput& in) const;
    double rateBrokerageByClass(const ApacBrokerInstalmentInput& in) const;
    double rateReserve(const ApacBrokerInstalmentInput& in) const;
    double rateCommissionByAge(const ApacBrokerInstalmentInput& in) const;
    double rateBrokerageForPeril(const ApacBrokerInstalmentInput& in) const;
    std::vector<std::string> validate(const ApacBrokerInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
