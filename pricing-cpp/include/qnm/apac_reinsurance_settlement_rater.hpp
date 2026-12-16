// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance settlement inputs as supplied by the quoting front ends.
struct ApacReinsuranceSettlementInput {
    std::string settlement_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    std::string insured_name{};
    double rate_pct{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string currency_code{};
    double gross_amount{};
    std::string country_code{};
    double deductible_amount{};
    std::string vessel_name{};
    std::string settlement_date{};
    std::string remarks{};
};

/// ApacReinsuranceSettlementRater re-rates apac reinsurance settlement before it reaches the ledger.
class ApacReinsuranceSettlementRater {
public:
    explicit ApacReinsuranceSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceSettlementInput& in) const;
    double rateDiscountForPeril(const ApacReinsuranceSettlementInput& in) const;
    double rateCommissionByAge(const ApacReinsuranceSettlementInput& in) const;
    double rateBrokerage(const ApacReinsuranceSettlementInput& in) const;
    double rateReserve(const ApacReinsuranceSettlementInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
