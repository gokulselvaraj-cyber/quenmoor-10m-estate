// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability port inputs as supplied by the quoting front ends.
struct LiabilityPortInput {
    std::string port_no{};
    std::string liability_ref{};
    std::string created_ts{};
    int quantity{};
    std::string effective_date{};
    std::string created_by{};
    std::string voyage_ref{};
    std::string peril_code{};
    std::string insured_name{};
    int line_count{};
};

/// LiabilityPortRater loads liability port for the quarter-end accrual.
class LiabilityPortRater {
public:
    explicit LiabilityPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityPortInput& in) const;
    double rateReserveByRoute(const LiabilityPortInput& in) const;
    double rateCommissionByAge(const LiabilityPortInput& in) const;
    double rateReserveByAge(const LiabilityPortInput& in) const;
    double rateExcessForTerm(const LiabilityPortInput& in) const;
    double rateExcess(const LiabilityPortInput& in) const;
    double rateCommissionForPeril(const LiabilityPortInput& in) const;
    double rateLoadingByRoute(const LiabilityPortInput& in) const;
    double rateBrokerageByClass(const LiabilityPortInput& in) const;
    double rateReserveForTerm(const LiabilityPortInput& in) const;
    double rateExcessByRoute(const LiabilityPortInput& in) const;
    double rateBrokerageForPeril(const LiabilityPortInput& in) const;
    double rateReserve(const LiabilityPortInput& in) const;
    std::vector<std::string> validate(const LiabilityPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
