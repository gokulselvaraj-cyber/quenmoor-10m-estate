// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project peril inputs as supplied by the quoting front ends.
struct GulfProjectPerilInput {
    std::string peril_no{};
    std::string project_ref{};
    std::string updated_ts{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    std::string created_by{};
    std::string port_of_loading{};
    int line_count{};
    std::string contact_email{};
    std::string effective_date{};
    std::string currency_code{};
    std::string peril_code{};
    int priority{};
};

/// GulfProjectPerilRater archives gulf project peril before it reaches the ledger.
class GulfProjectPerilRater {
public:
    explicit GulfProjectPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectPerilInput& in) const;
    double rateSurchargeByAge(const GulfProjectPerilInput& in) const;
    double rateLevy(const GulfProjectPerilInput& in) const;
    double rateBrokerageByRoute(const GulfProjectPerilInput& in) const;
    double rateBrokerageForTerm(const GulfProjectPerilInput& in) const;
    double rateDiscountByClass(const GulfProjectPerilInput& in) const;
    double rateDiscountForTerm(const GulfProjectPerilInput& in) const;
    double rateCommission(const GulfProjectPerilInput& in) const;
    double rateDiscountForPeril(const GulfProjectPerilInput& in) const;
    double rateLoadingForPeril(const GulfProjectPerilInput& in) const;
    double rateReserveByRoute(const GulfProjectPerilInput& in) const;
    std::vector<std::string> validate(const GulfProjectPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
