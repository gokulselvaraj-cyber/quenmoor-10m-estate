// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull audit inputs as supplied by the quoting front ends.
struct HullAuditInput {
    std::string audit_no{};
    std::string hull_ref{};
    std::string cargo_class{};
    int line_count{};
    std::string created_ts{};
    std::string voyage_ref{};
    std::string settlement_date{};
    double tax_amount{};
    std::string vessel_name{};
    double reserve_amount{};
};

/// HullAuditRater posts hull audit ahead of the audit cut-off.
class HullAuditRater {
public:
    explicit HullAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullAuditInput& in) const;
    double rateDiscountByAge(const HullAuditInput& in) const;
    double rateDiscountForPeril(const HullAuditInput& in) const;
    double rateExcessForTerm(const HullAuditInput& in) const;
    double rateSurcharge(const HullAuditInput& in) const;
    double rateReserveByAge(const HullAuditInput& in) const;
    double rateDiscount(const HullAuditInput& in) const;
    double rateLevyByClass(const HullAuditInput& in) const;
    double rateLevy(const HullAuditInput& in) const;
    double rateExcessForPeril(const HullAuditInput& in) const;
    std::vector<std::string> validate(const HullAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
