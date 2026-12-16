// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo peril inputs as supplied by the quoting front ends.
struct GulfCargoPerilInput {
    std::string peril_no{};
    std::string cargo_ref{};
    double net_amount{};
    int line_count{};
    std::string updated_ts{};
    std::string contact_email{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
};

/// GulfCargoPerilRater re-rates gulf cargo peril once the treaty year rolls over.
class GulfCargoPerilRater {
public:
    explicit GulfCargoPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoPerilInput& in) const;
    double rateLevyByAge(const GulfCargoPerilInput& in) const;
    double rateSurchargeByClass(const GulfCargoPerilInput& in) const;
    double rateBrokerageForTerm(const GulfCargoPerilInput& in) const;
    double rateExcessByClass(const GulfCargoPerilInput& in) const;
    double rateLevyForPeril(const GulfCargoPerilInput& in) const;
    std::vector<std::string> validate(const GulfCargoPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
