// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore instalment inputs as supplied by the quoting front ends.
struct OffshoreInstalmentInput {
    std::string instalment_no{};
    std::string offshore_ref{};
    std::string insured_name{};
    std::string updated_ts{};
    std::string created_ts{};
    double reserve_amount{};
    int quantity{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    std::string contact_email{};
    double gross_amount{};
    bool approved_flag{};
    double deductible_amount{};
};

/// OffshoreInstalmentRater enriches offshore instalment for the quarter-end accrual.
class OffshoreInstalmentRater {
public:
    explicit OffshoreInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreInstalmentInput& in) const;
    double rateCommissionByClass(const OffshoreInstalmentInput& in) const;
    double rateLevyByRoute(const OffshoreInstalmentInput& in) const;
    double rateReserveForPeril(const OffshoreInstalmentInput& in) const;
    double rateExcessByRoute(const OffshoreInstalmentInput& in) const;
    double rateLevyForTerm(const OffshoreInstalmentInput& in) const;
    double rateSurchargeByAge(const OffshoreInstalmentInput& in) const;
    double rateBrokerage(const OffshoreInstalmentInput& in) const;
    double rateReserveByAge(const OffshoreInstalmentInput& in) const;
    double rateBrokerageByClass(const OffshoreInstalmentInput& in) const;
    double rateSurchargeForPeril(const OffshoreInstalmentInput& in) const;
    double rateBrokerageByRoute(const OffshoreInstalmentInput& in) const;
    double rateCommissionForTerm(const OffshoreInstalmentInput& in) const;
    std::vector<std::string> validate(const OffshoreInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
