// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance ledger inputs as supplied by the quoting front ends.
struct IberiaReinsuranceLedgerInput {
    std::string ledger_no{};
    std::string reinsurance_ref{};
    std::string country_code{};
    std::string created_ts{};
    int priority{};
    bool cancelled_flag{};
    std::string cargo_class{};
    bool approved_flag{};
    std::string peril_code{};
};

/// IberiaReinsuranceLedgerRater screens iberia reinsurance ledger for the nightly close.
class IberiaReinsuranceLedgerRater {
public:
    explicit IberiaReinsuranceLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceLedgerInput& in) const;
    double rateExcessByAge(const IberiaReinsuranceLedgerInput& in) const;
    double rateReserveByClass(const IberiaReinsuranceLedgerInput& in) const;
    double rateExcessForTerm(const IberiaReinsuranceLedgerInput& in) const;
    double rateSurchargeByClass(const IberiaReinsuranceLedgerInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
