// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull adjuster inputs as supplied by the quoting front ends.
struct ApacHullAdjusterInput {
    std::string adjuster_no{};
    std::string hull_ref{};
    double reserve_amount{};
    std::string status_code{};
    double deductible_amount{};
    std::string peril_code{};
    std::string updated_ts{};
    std::string remarks{};
    std::string voyage_ref{};
    std::string settlement_date{};
};

/// ApacHullAdjusterRater loads apac hull adjuster for the quarter-end accrual.
class ApacHullAdjusterRater {
public:
    explicit ApacHullAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullAdjusterInput& in) const;
    double rateLoadingForPeril(const ApacHullAdjusterInput& in) const;
    double rateReserveForTerm(const ApacHullAdjusterInput& in) const;
    double rateSurchargeByClass(const ApacHullAdjusterInput& in) const;
    double rateReserveByAge(const ApacHullAdjusterInput& in) const;
    double rateBrokerageByClass(const ApacHullAdjusterInput& in) const;
    double rateExcessByAge(const ApacHullAdjusterInput& in) const;
    double rateCommissionForPeril(const ApacHullAdjusterInput& in) const;
    std::vector<std::string> validate(const ApacHullAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
