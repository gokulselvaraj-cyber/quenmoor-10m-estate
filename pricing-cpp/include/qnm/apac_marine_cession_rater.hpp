// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine cession inputs as supplied by the quoting front ends.
struct ApacMarineCessionInput {
    std::string cession_no{};
    std::string marine_ref{};
    double sum_insured{};
    std::string created_by{};
    int container_count{};
    std::string vessel_name{};
    bool lien_flag{};
    int priority{};
    std::string country_code{};
};

/// ApacMarineCessionRater reports on apac marine cession for the quarter-end accrual.
class ApacMarineCessionRater {
public:
    explicit ApacMarineCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineCessionInput& in) const;
    double rateBrokerageByAge(const ApacMarineCessionInput& in) const;
    double rateSurcharge(const ApacMarineCessionInput& in) const;
    double rateBrokerageByRoute(const ApacMarineCessionInput& in) const;
    double rateBrokerageForTerm(const ApacMarineCessionInput& in) const;
    std::vector<std::string> validate(const ApacMarineCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
