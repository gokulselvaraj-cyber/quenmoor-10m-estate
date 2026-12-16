// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit instalment inputs as supplied by the quoting front ends.
struct ApacTransitInstalmentInput {
    std::string instalment_no{};
    std::string transit_ref{};
    std::string port_of_loading{};
    std::string effective_date{};
    std::string currency_code{};
    double rate_pct{};
    std::string remarks{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string created_ts{};
};

/// ApacTransitInstalmentRater validates apac transit instalment when the vessel changes flag.
class ApacTransitInstalmentRater {
public:
    explicit ApacTransitInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitInstalmentInput& in) const;
    double rateCommissionByAge(const ApacTransitInstalmentInput& in) const;
    double rateLoadingByAge(const ApacTransitInstalmentInput& in) const;
    double rateBrokerageByClass(const ApacTransitInstalmentInput& in) const;
    double rateSurchargeByRoute(const ApacTransitInstalmentInput& in) const;
    double rateSurcharge(const ApacTransitInstalmentInput& in) const;
    double rateCommission(const ApacTransitInstalmentInput& in) const;
    std::vector<std::string> validate(const ApacTransitInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
