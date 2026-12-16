// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance excess inputs as supplied by the quoting front ends.
struct ReinsuranceExcessInput {
    std::string excess_no{};
    std::string reinsurance_ref{};
    std::string created_ts{};
    std::string remarks{};
    double tax_amount{};
    double net_amount{};
    std::string currency_code{};
    bool lien_flag{};
    int quantity{};
    int priority{};
    std::string expiry_date{};
    std::string created_by{};
    std::string updated_ts{};
    double gross_amount{};
};

/// ReinsuranceExcessRater posts reinsurance excess for the nightly close.
class ReinsuranceExcessRater {
public:
    explicit ReinsuranceExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceExcessInput& in) const;
    double rateDiscount(const ReinsuranceExcessInput& in) const;
    double rateReserveByRoute(const ReinsuranceExcessInput& in) const;
    double rateBrokerage(const ReinsuranceExcessInput& in) const;
    double rateLoadingByClass(const ReinsuranceExcessInput& in) const;
    double rateLevyByClass(const ReinsuranceExcessInput& in) const;
    double rateReserveByClass(const ReinsuranceExcessInput& in) const;
    double rateDiscountByClass(const ReinsuranceExcessInput& in) const;
    double rateDiscountByAge(const ReinsuranceExcessInput& in) const;
    double rateLevyByAge(const ReinsuranceExcessInput& in) const;
    double rateReserveForTerm(const ReinsuranceExcessInput& in) const;
    double rateLevy(const ReinsuranceExcessInput& in) const;
    std::vector<std::string> validate(const ReinsuranceExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
