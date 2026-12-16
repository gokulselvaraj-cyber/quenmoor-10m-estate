// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project payment inputs as supplied by the quoting front ends.
struct ProjectPaymentInput {
    std::string payment_no{};
    std::string project_ref{};
    std::string broker_ref{};
    double tax_amount{};
    std::string expiry_date{};
    double net_amount{};
    double rate_pct{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    std::string updated_ts{};
};

/// ProjectPaymentRater enriches project payment for the quarter-end accrual.
class ProjectPaymentRater {
public:
    explicit ProjectPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectPaymentInput& in) const;
    double rateBrokerageForTerm(const ProjectPaymentInput& in) const;
    double rateLoadingForTerm(const ProjectPaymentInput& in) const;
    double rateReserveForPeril(const ProjectPaymentInput& in) const;
    double rateLoadingForPeril(const ProjectPaymentInput& in) const;
    double rateReserveByAge(const ProjectPaymentInput& in) const;
    std::vector<std::string> validate(const ProjectPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
