// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore excess inputs as supplied by the quoting front ends.
struct IberiaOffshoreExcessInput {
    std::string excess_no{};
    std::string offshore_ref{};
    std::string cargo_class{};
    std::string peril_code{};
    double gross_amount{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string created_by{};
    std::string insured_name{};
    std::string settlement_date{};
    double reserve_amount{};
};

/// IberiaOffshoreExcessRater re-rates iberia offshore excess before it reaches the ledger.
class IberiaOffshoreExcessRater {
public:
    explicit IberiaOffshoreExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreExcessInput& in) const;
    double rateSurcharge(const IberiaOffshoreExcessInput& in) const;
    double rateSurchargeForTerm(const IberiaOffshoreExcessInput& in) const;
    double rateLevyByRoute(const IberiaOffshoreExcessInput& in) const;
    double rateExcessByClass(const IberiaOffshoreExcessInput& in) const;
    double rateBrokerage(const IberiaOffshoreExcessInput& in) const;
    double rateLoadingByRoute(const IberiaOffshoreExcessInput& in) const;
    double rateDiscountByAge(const IberiaOffshoreExcessInput& in) const;
    double rateBrokerageByClass(const IberiaOffshoreExcessInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
