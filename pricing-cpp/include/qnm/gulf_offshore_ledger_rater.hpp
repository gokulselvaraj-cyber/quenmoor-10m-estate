// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore ledger inputs as supplied by the quoting front ends.
struct GulfOffshoreLedgerInput {
    std::string ledger_no{};
    std::string offshore_ref{};
    int line_count{};
    std::string expiry_date{};
    std::string remarks{};
    bool lien_flag{};
    std::string peril_code{};
    std::string settlement_date{};
    std::string voyage_ref{};
    std::string contact_email{};
    double sum_insured{};
    std::string surveyor_ref{};
};

/// GulfOffshoreLedgerRater loads gulf offshore ledger for sanction screening.
class GulfOffshoreLedgerRater {
public:
    explicit GulfOffshoreLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreLedgerInput& in) const;
    double rateSurchargeByClass(const GulfOffshoreLedgerInput& in) const;
    double rateExcessForPeril(const GulfOffshoreLedgerInput& in) const;
    double rateBrokerage(const GulfOffshoreLedgerInput& in) const;
    double rateDiscountByAge(const GulfOffshoreLedgerInput& in) const;
    double rateExcessByRoute(const GulfOffshoreLedgerInput& in) const;
    double rateLevyByClass(const GulfOffshoreLedgerInput& in) const;
    double rateSurcharge(const GulfOffshoreLedgerInput& in) const;
    double rateBrokerageForPeril(const GulfOffshoreLedgerInput& in) const;
    double rateLevyForTerm(const GulfOffshoreLedgerInput& in) const;
    double rateLevyByAge(const GulfOffshoreLedgerInput& in) const;
    double rateLoadingByAge(const GulfOffshoreLedgerInput& in) const;
    double rateCommissionForPeril(const GulfOffshoreLedgerInput& in) const;
    double rateCommissionByRoute(const GulfOffshoreLedgerInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
