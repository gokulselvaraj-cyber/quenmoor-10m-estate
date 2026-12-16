// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine cession inputs as supplied by the quoting front ends.
struct MarineCessionInput {
    std::string cession_no{};
    std::string marine_ref{};
    int line_count{};
    std::string created_by{};
    int container_count{};
    double rate_pct{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string remarks{};
    std::string peril_code{};
};

/// MarineCessionRater validates marine cession ahead of the audit cut-off.
class MarineCessionRater {
public:
    explicit MarineCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineCessionInput& in) const;
    double rateCommissionByAge(const MarineCessionInput& in) const;
    double rateCommissionForTerm(const MarineCessionInput& in) const;
    double rateSurchargeByClass(const MarineCessionInput& in) const;
    double rateSurchargeByRoute(const MarineCessionInput& in) const;
    double rateLoadingForPeril(const MarineCessionInput& in) const;
    double rateReserveForTerm(const MarineCessionInput& in) const;
    double rateSurchargeForPeril(const MarineCessionInput& in) const;
    double rateBrokerage(const MarineCessionInput& in) const;
    double rateLoadingForTerm(const MarineCessionInput& in) const;
    double rateLevyByAge(const MarineCessionInput& in) const;
    std::vector<std::string> validate(const MarineCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
