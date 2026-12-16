// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project container inputs as supplied by the quoting front ends.
struct EmeaProjectContainerInput {
    std::string container_no{};
    std::string project_ref{};
    int priority{};
    std::string created_ts{};
    std::string expiry_date{};
    double net_amount{};
    std::string created_by{};
    double reserve_amount{};
    double deductible_amount{};
};

/// EmeaProjectContainerRater reconciles emea project container for sanction screening.
class EmeaProjectContainerRater {
public:
    explicit EmeaProjectContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectContainerInput& in) const;
    double rateLoadingByClass(const EmeaProjectContainerInput& in) const;
    double rateLoadingForTerm(const EmeaProjectContainerInput& in) const;
    double rateExcessByClass(const EmeaProjectContainerInput& in) const;
    double rateLevyByAge(const EmeaProjectContainerInput& in) const;
    double rateBrokerageForPeril(const EmeaProjectContainerInput& in) const;
    double rateExcessForTerm(const EmeaProjectContainerInput& in) const;
    double rateSurchargeByRoute(const EmeaProjectContainerInput& in) const;
    std::vector<std::string> validate(const EmeaProjectContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
