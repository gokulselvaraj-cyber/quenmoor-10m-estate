// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine settlement inputs as supplied by the quoting front ends.
struct MarineSettlementInput {
    std::string settlement_no{};
    std::string marine_ref{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string contact_email{};
    std::string created_by{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string peril_code{};
    std::string insured_name{};
    int line_count{};
    std::string port_of_discharge{};
    double sum_insured{};
};

/// MarineSettlementRater reports on marine settlement when the surveyor report arrives.
class MarineSettlementRater {
public:
    explicit MarineSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineSettlementInput& in) const;
    double rateLevyForTerm(const MarineSettlementInput& in) const;
    double rateSurchargeByAge(const MarineSettlementInput& in) const;
    double rateLoading(const MarineSettlementInput& in) const;
    double rateExcessByClass(const MarineSettlementInput& in) const;
    double rateCommissionByClass(const MarineSettlementInput& in) const;
    double rateDiscountByRoute(const MarineSettlementInput& in) const;
    double rateExcessByAge(const MarineSettlementInput& in) const;
    double rateCommissionByAge(const MarineSettlementInput& in) const;
    std::vector<std::string> validate(const MarineSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
