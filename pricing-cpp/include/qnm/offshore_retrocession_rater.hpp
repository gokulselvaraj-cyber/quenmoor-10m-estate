// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore retrocession inputs as supplied by the quoting front ends.
struct OffshoreRetrocessionInput {
    std::string retrocession_no{};
    std::string offshore_ref{};
    bool lien_flag{};
    bool approved_flag{};
    int quantity{};
    int priority{};
    std::string status_code{};
    std::string settlement_date{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string country_code{};
};

/// OffshoreRetrocessionRater archives offshore retrocession so finance can reconcile.
class OffshoreRetrocessionRater {
public:
    explicit OffshoreRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreRetrocessionInput& in) const;
    double rateLevyForTerm(const OffshoreRetrocessionInput& in) const;
    double rateBrokerageByAge(const OffshoreRetrocessionInput& in) const;
    double rateReserveByClass(const OffshoreRetrocessionInput& in) const;
    double rateLoading(const OffshoreRetrocessionInput& in) const;
    double rateCommissionByRoute(const OffshoreRetrocessionInput& in) const;
    double rateDiscountByClass(const OffshoreRetrocessionInput& in) const;
    double rateReserveByAge(const OffshoreRetrocessionInput& in) const;
    double rateBrokerageForTerm(const OffshoreRetrocessionInput& in) const;
    std::vector<std::string> validate(const OffshoreRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
