// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo peril inputs as supplied by the quoting front ends.
struct ApacCargoPerilInput {
    std::string peril_no{};
    std::string cargo_ref{};
    std::string updated_ts{};
    double rate_pct{};
    std::string cargo_class{};
    int priority{};
    std::string treaty_ref{};
    std::string created_by{};
    std::string voyage_ref{};
    double net_amount{};
    std::string contact_email{};
};

/// ApacCargoPerilRater posts apac cargo peril ahead of the audit cut-off.
class ApacCargoPerilRater {
public:
    explicit ApacCargoPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoPerilInput& in) const;
    double rateExcessByAge(const ApacCargoPerilInput& in) const;
    double rateReserveByRoute(const ApacCargoPerilInput& in) const;
    double rateDiscountByAge(const ApacCargoPerilInput& in) const;
    double rateDiscount(const ApacCargoPerilInput& in) const;
    double rateReserveForTerm(const ApacCargoPerilInput& in) const;
    double rateBrokerageByRoute(const ApacCargoPerilInput& in) const;
    double rateBrokerageByAge(const ApacCargoPerilInput& in) const;
    double rateDiscountByRoute(const ApacCargoPerilInput& in) const;
    double rateBrokerageByClass(const ApacCargoPerilInput& in) const;
    std::vector<std::string> validate(const ApacCargoPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
