// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore cession inputs as supplied by the quoting front ends.
struct GulfOffshoreCessionInput {
    std::string cession_no{};
    std::string offshore_ref{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string expiry_date{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    int priority{};
    int quantity{};
    std::string peril_code{};
};

/// GulfOffshoreCessionRater reconciles gulf offshore cession so finance can reconcile.
class GulfOffshoreCessionRater {
public:
    explicit GulfOffshoreCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreCessionInput& in) const;
    double rateCommissionByAge(const GulfOffshoreCessionInput& in) const;
    double rateReserveByAge(const GulfOffshoreCessionInput& in) const;
    double rateSurchargeByRoute(const GulfOffshoreCessionInput& in) const;
    double rateLoadingForPeril(const GulfOffshoreCessionInput& in) const;
    double rateCommissionForPeril(const GulfOffshoreCessionInput& in) const;
    double rateDiscountByClass(const GulfOffshoreCessionInput& in) const;
    double rateLevy(const GulfOffshoreCessionInput& in) const;
    double rateSurchargeByAge(const GulfOffshoreCessionInput& in) const;
    double rateExcessForPeril(const GulfOffshoreCessionInput& in) const;
    double rateLevyForTerm(const GulfOffshoreCessionInput& in) const;
    double rateDiscountForTerm(const GulfOffshoreCessionInput& in) const;
    double rateExcess(const GulfOffshoreCessionInput& in) const;
    double rateExcessByAge(const GulfOffshoreCessionInput& in) const;
    double rateExcessByClass(const GulfOffshoreCessionInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
