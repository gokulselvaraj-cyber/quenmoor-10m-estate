// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore instalment inputs as supplied by the quoting front ends.
struct ApacOffshoreInstalmentInput {
    std::string instalment_no{};
    std::string offshore_ref{};
    bool approved_flag{};
    std::string currency_code{};
    std::string status_code{};
    double deductible_amount{};
    int container_count{};
    std::string cargo_class{};
    std::string created_ts{};
    std::string surveyor_ref{};
};

/// ApacOffshoreInstalmentRater screens apac offshore instalment for the claims handler queue.
class ApacOffshoreInstalmentRater {
public:
    explicit ApacOffshoreInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreInstalmentInput& in) const;
    double rateDiscountByClass(const ApacOffshoreInstalmentInput& in) const;
    double rateLevy(const ApacOffshoreInstalmentInput& in) const;
    double rateSurcharge(const ApacOffshoreInstalmentInput& in) const;
    double rateReserveForTerm(const ApacOffshoreInstalmentInput& in) const;
    double rateBrokerageForPeril(const ApacOffshoreInstalmentInput& in) const;
    double rateDiscountByAge(const ApacOffshoreInstalmentInput& in) const;
    double rateLevyByClass(const ApacOffshoreInstalmentInput& in) const;
    double rateLevyByAge(const ApacOffshoreInstalmentInput& in) const;
    double rateReserveByClass(const ApacOffshoreInstalmentInput& in) const;
    double rateReserveByRoute(const ApacOffshoreInstalmentInput& in) const;
    double rateBrokerageByRoute(const ApacOffshoreInstalmentInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
