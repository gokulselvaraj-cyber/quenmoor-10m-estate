// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland container inputs as supplied by the quoting front ends.
struct AmerInlandContainerInput {
    std::string container_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    int priority{};
    std::string remarks{};
    int container_count{};
    std::string cargo_class{};
    std::string country_code{};
    int line_count{};
    std::string voyage_ref{};
    std::string effective_date{};
};

/// AmerInlandContainerRater allocates amer inland container for sanction screening.
class AmerInlandContainerRater {
public:
    explicit AmerInlandContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandContainerInput& in) const;
    double rateLoading(const AmerInlandContainerInput& in) const;
    double rateExcessByRoute(const AmerInlandContainerInput& in) const;
    double rateExcessForTerm(const AmerInlandContainerInput& in) const;
    double rateExcessForPeril(const AmerInlandContainerInput& in) const;
    double rateExcess(const AmerInlandContainerInput& in) const;
    double rateReserveByClass(const AmerInlandContainerInput& in) const;
    double rateLevyByClass(const AmerInlandContainerInput& in) const;
    double rateBrokerageByAge(const AmerInlandContainerInput& in) const;
    std::vector<std::string> validate(const AmerInlandContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
