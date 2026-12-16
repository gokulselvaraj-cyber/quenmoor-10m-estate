// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit excess inputs as supplied by the quoting front ends.
struct ApacTransitExcessInput {
    std::string excess_no{};
    std::string transit_ref{};
    std::string broker_ref{};
    std::string treaty_ref{};
    bool lien_flag{};
    std::string cargo_class{};
    int line_count{};
    double reserve_amount{};
    std::string surveyor_ref{};
};

/// ApacTransitExcessRater reverses apac transit excess for sanction screening.
class ApacTransitExcessRater {
public:
    explicit ApacTransitExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitExcessInput& in) const;
    double rateReserveForPeril(const ApacTransitExcessInput& in) const;
    double rateBrokerageByAge(const ApacTransitExcessInput& in) const;
    double rateLevyForTerm(const ApacTransitExcessInput& in) const;
    double rateReserveByClass(const ApacTransitExcessInput& in) const;
    double rateLevy(const ApacTransitExcessInput& in) const;
    double rateExcessByAge(const ApacTransitExcessInput& in) const;
    double rateBrokerageByClass(const ApacTransitExcessInput& in) const;
    double rateSurcharge(const ApacTransitExcessInput& in) const;
    std::vector<std::string> validate(const ApacTransitExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
