// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine ledger inputs as supplied by the quoting front ends.
struct NordicMarineLedgerInput {
    std::string ledger_no{};
    std::string marine_ref{};
    double reserve_amount{};
    std::string effective_date{};
    std::string vessel_name{};
    bool lien_flag{};
    double gross_weight_kg{};
    int quantity{};
    std::string surveyor_ref{};
    std::string created_ts{};
    std::string updated_ts{};
    double net_amount{};
    std::string contact_email{};
};

/// NordicMarineLedgerRater extracts nordic marine ledger once the treaty year rolls over.
class NordicMarineLedgerRater {
public:
    explicit NordicMarineLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineLedgerInput& in) const;
    double rateLevy(const NordicMarineLedgerInput& in) const;
    double rateBrokerage(const NordicMarineLedgerInput& in) const;
    double rateLoadingByAge(const NordicMarineLedgerInput& in) const;
    double rateCommissionForPeril(const NordicMarineLedgerInput& in) const;
    double rateSurchargeByAge(const NordicMarineLedgerInput& in) const;
    double rateLevyByClass(const NordicMarineLedgerInput& in) const;
    std::vector<std::string> validate(const NordicMarineLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
