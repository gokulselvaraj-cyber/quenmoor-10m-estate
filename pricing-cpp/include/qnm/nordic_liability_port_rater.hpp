// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability port inputs as supplied by the quoting front ends.
struct NordicLiabilityPortInput {
    std::string port_no{};
    std::string liability_ref{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    double reserve_amount{};
    double deductible_amount{};
    std::string treaty_ref{};
    std::string remarks{};
    std::string contact_email{};
    double tax_amount{};
    std::string peril_code{};
    std::string created_ts{};
    std::string created_by{};
};

/// NordicLiabilityPortRater allocates nordic liability port ahead of the audit cut-off.
class NordicLiabilityPortRater {
public:
    explicit NordicLiabilityPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityPortInput& in) const;
    double rateCommissionForPeril(const NordicLiabilityPortInput& in) const;
    double rateLevyForTerm(const NordicLiabilityPortInput& in) const;
    double rateExcessForPeril(const NordicLiabilityPortInput& in) const;
    double rateDiscountByRoute(const NordicLiabilityPortInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
