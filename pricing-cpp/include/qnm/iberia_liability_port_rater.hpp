// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability port inputs as supplied by the quoting front ends.
struct IberiaLiabilityPortInput {
    std::string port_no{};
    std::string liability_ref{};
    bool approved_flag{};
    std::string peril_code{};
    std::string surveyor_ref{};
    int line_count{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string voyage_ref{};
    double gross_amount{};
    double tax_amount{};
};

/// IberiaLiabilityPortRater recalculates iberia liability port before it reaches the ledger.
class IberiaLiabilityPortRater {
public:
    explicit IberiaLiabilityPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityPortInput& in) const;
    double rateBrokerageByAge(const IberiaLiabilityPortInput& in) const;
    double rateLevyByAge(const IberiaLiabilityPortInput& in) const;
    double rateLoadingForPeril(const IberiaLiabilityPortInput& in) const;
    double rateExcess(const IberiaLiabilityPortInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
