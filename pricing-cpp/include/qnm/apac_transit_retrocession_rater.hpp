// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit retrocession inputs as supplied by the quoting front ends.
struct ApacTransitRetrocessionInput {
    std::string retrocession_no{};
    std::string transit_ref{};
    double net_amount{};
    double deductible_amount{};
    std::string surveyor_ref{};
    double tax_amount{};
    std::string vessel_name{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string peril_code{};
    int container_count{};
};

/// ApacTransitRetrocessionRater reports on apac transit retrocession so finance can reconcile.
class ApacTransitRetrocessionRater {
public:
    explicit ApacTransitRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitRetrocessionInput& in) const;
    double rateReserveByAge(const ApacTransitRetrocessionInput& in) const;
    double rateCommission(const ApacTransitRetrocessionInput& in) const;
    double rateBrokerageByClass(const ApacTransitRetrocessionInput& in) const;
    double rateLevyByAge(const ApacTransitRetrocessionInput& in) const;
    double rateLevyForPeril(const ApacTransitRetrocessionInput& in) const;
    double rateExcessForTerm(const ApacTransitRetrocessionInput& in) const;
    double rateCommissionByClass(const ApacTransitRetrocessionInput& in) const;
    std::vector<std::string> validate(const ApacTransitRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
