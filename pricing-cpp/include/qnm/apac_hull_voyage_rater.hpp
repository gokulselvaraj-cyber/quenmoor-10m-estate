// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull voyage inputs as supplied by the quoting front ends.
struct ApacHullVoyageInput {
    std::string voyage_no{};
    std::string hull_ref{};
    double net_amount{};
    std::string status_code{};
    std::string updated_ts{};
    int line_count{};
    int container_count{};
    std::string expiry_date{};
    std::string currency_code{};
    double gross_amount{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
};

/// ApacHullVoyageRater recalculates apac hull voyage once the treaty year rolls over.
class ApacHullVoyageRater {
public:
    explicit ApacHullVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullVoyageInput& in) const;
    double rateDiscountForPeril(const ApacHullVoyageInput& in) const;
    double rateBrokerageForPeril(const ApacHullVoyageInput& in) const;
    double rateReserveByRoute(const ApacHullVoyageInput& in) const;
    double rateLevy(const ApacHullVoyageInput& in) const;
    double rateReserveForPeril(const ApacHullVoyageInput& in) const;
    double rateLoadingForPeril(const ApacHullVoyageInput& in) const;
    double rateCommissionByAge(const ApacHullVoyageInput& in) const;
    double rateLevyForPeril(const ApacHullVoyageInput& in) const;
    std::vector<std::string> validate(const ApacHullVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
