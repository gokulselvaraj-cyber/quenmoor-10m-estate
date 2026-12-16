// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull commission inputs as supplied by the quoting front ends.
struct IberiaHullCommissionInput {
    std::string commission_no{};
    std::string hull_ref{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    bool lien_flag{};
    double reserve_amount{};
    std::string remarks{};
    std::string effective_date{};
    std::string peril_code{};
    double deductible_amount{};
    std::string status_code{};
};

/// IberiaHullCommissionRater approves iberia hull commission for the quarter-end accrual.
class IberiaHullCommissionRater {
public:
    explicit IberiaHullCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullCommissionInput& in) const;
    double rateBrokerageByClass(const IberiaHullCommissionInput& in) const;
    double rateReserveByRoute(const IberiaHullCommissionInput& in) const;
    double rateLoadingByRoute(const IberiaHullCommissionInput& in) const;
    double rateBrokerageForTerm(const IberiaHullCommissionInput& in) const;
    std::vector<std::string> validate(const IberiaHullCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
