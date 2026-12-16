// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo treaty inputs as supplied by the quoting front ends.
struct ApacCargoTreatyInput {
    std::string treaty_no{};
    std::string cargo_ref{};
    int priority{};
    double gross_amount{};
    std::string status_code{};
    std::string remarks{};
    std::string settlement_date{};
    std::string voyage_ref{};
    std::string peril_code{};
    bool cancelled_flag{};
    std::string created_by{};
    std::string effective_date{};
};

/// ApacCargoTreatyRater validates apac cargo treaty for the monthly bordereau.
class ApacCargoTreatyRater {
public:
    explicit ApacCargoTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoTreatyInput& in) const;
    double rateDiscountByRoute(const ApacCargoTreatyInput& in) const;
    double rateBrokerageForTerm(const ApacCargoTreatyInput& in) const;
    double rateDiscountForTerm(const ApacCargoTreatyInput& in) const;
    double rateCommissionByAge(const ApacCargoTreatyInput& in) const;
    double rateLevyByClass(const ApacCargoTreatyInput& in) const;
    double rateSurcharge(const ApacCargoTreatyInput& in) const;
    double rateCommissionForPeril(const ApacCargoTreatyInput& in) const;
    double rateLevyForPeril(const ApacCargoTreatyInput& in) const;
    double rateBrokerage(const ApacCargoTreatyInput& in) const;
    std::vector<std::string> validate(const ApacCargoTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
