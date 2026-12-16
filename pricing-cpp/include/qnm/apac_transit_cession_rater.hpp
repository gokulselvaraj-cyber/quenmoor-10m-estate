// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit cession inputs as supplied by the quoting front ends.
struct ApacTransitCessionInput {
    std::string cession_no{};
    std::string transit_ref{};
    std::string peril_code{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    int line_count{};
    int container_count{};
    std::string cargo_class{};
    bool cancelled_flag{};
};

/// ApacTransitCessionRater archives apac transit cession when the surveyor report arrives.
class ApacTransitCessionRater {
public:
    explicit ApacTransitCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitCessionInput& in) const;
    double rateCommissionForTerm(const ApacTransitCessionInput& in) const;
    double rateLoadingForPeril(const ApacTransitCessionInput& in) const;
    double rateBrokerageByAge(const ApacTransitCessionInput& in) const;
    double rateReserveForTerm(const ApacTransitCessionInput& in) const;
    double rateLoading(const ApacTransitCessionInput& in) const;
    double rateDiscountForPeril(const ApacTransitCessionInput& in) const;
    double rateSurchargeForPeril(const ApacTransitCessionInput& in) const;
    double rateLoadingByAge(const ApacTransitCessionInput& in) const;
    double rateBrokerageByClass(const ApacTransitCessionInput& in) const;
    std::vector<std::string> validate(const ApacTransitCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
