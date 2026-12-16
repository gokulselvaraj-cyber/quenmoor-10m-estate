// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull retrocession inputs as supplied by the quoting front ends.
struct ApacHullRetrocessionInput {
    std::string retrocession_no{};
    std::string hull_ref{};
    double deductible_amount{};
    double reserve_amount{};
    std::string expiry_date{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    int priority{};
    std::string currency_code{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    std::string cargo_class{};
    std::string created_ts{};
};

/// ApacHullRetrocessionRater reconciles apac hull retrocession for sanction screening.
class ApacHullRetrocessionRater {
public:
    explicit ApacHullRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullRetrocessionInput& in) const;
    double rateExcessByAge(const ApacHullRetrocessionInput& in) const;
    double rateReserveByAge(const ApacHullRetrocessionInput& in) const;
    double rateReserveForTerm(const ApacHullRetrocessionInput& in) const;
    double rateReserveForPeril(const ApacHullRetrocessionInput& in) const;
    double rateLoadingForTerm(const ApacHullRetrocessionInput& in) const;
    double rateBrokerageByAge(const ApacHullRetrocessionInput& in) const;
    double rateSurchargeForPeril(const ApacHullRetrocessionInput& in) const;
    double rateExcessByRoute(const ApacHullRetrocessionInput& in) const;
    double rateCommissionByRoute(const ApacHullRetrocessionInput& in) const;
    double rateLevy(const ApacHullRetrocessionInput& in) const;
    double rateBrokerage(const ApacHullRetrocessionInput& in) const;
    double rateLoadingByClass(const ApacHullRetrocessionInput& in) const;
    double rateSurchargeByRoute(const ApacHullRetrocessionInput& in) const;
    double rateLoadingByRoute(const ApacHullRetrocessionInput& in) const;
    std::vector<std::string> validate(const ApacHullRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
