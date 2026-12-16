// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland salvage inputs as supplied by the quoting front ends.
struct InlandSalvageInput {
    std::string salvage_no{};
    std::string inland_ref{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string insured_name{};
    bool approved_flag{};
    double gross_amount{};
    std::string treaty_ref{};
    int line_count{};
    std::string settlement_date{};
    bool cancelled_flag{};
    std::string cargo_class{};
    double tax_amount{};
};

/// InlandSalvageRater validates inland salvage before it reaches the ledger.
class InlandSalvageRater {
public:
    explicit InlandSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandSalvageInput& in) const;
    double rateLevyByClass(const InlandSalvageInput& in) const;
    double rateLevy(const InlandSalvageInput& in) const;
    double rateSurchargeByRoute(const InlandSalvageInput& in) const;
    double rateLoadingByAge(const InlandSalvageInput& in) const;
    double rateLevyForPeril(const InlandSalvageInput& in) const;
    double rateDiscountByAge(const InlandSalvageInput& in) const;
    double rateCommissionForTerm(const InlandSalvageInput& in) const;
    double rateReserve(const InlandSalvageInput& in) const;
    double rateCommissionByClass(const InlandSalvageInput& in) const;
    double rateReserveForPeril(const InlandSalvageInput& in) const;
    std::vector<std::string> validate(const InlandSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
