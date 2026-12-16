// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project ledger inputs as supplied by the quoting front ends.
struct IberiaProjectLedgerInput {
    std::string ledger_no{};
    std::string project_ref{};
    std::string broker_ref{};
    std::string remarks{};
    int priority{};
    int quantity{};
    std::string created_by{};
    int container_count{};
    bool approved_flag{};
    double sum_insured{};
    int line_count{};
    std::string port_of_discharge{};
};

/// IberiaProjectLedgerRater posts iberia project ledger when the vessel changes flag.
class IberiaProjectLedgerRater {
public:
    explicit IberiaProjectLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectLedgerInput& in) const;
    double rateSurchargeByRoute(const IberiaProjectLedgerInput& in) const;
    double rateExcessForTerm(const IberiaProjectLedgerInput& in) const;
    double rateReserveForPeril(const IberiaProjectLedgerInput& in) const;
    double rateCommissionByRoute(const IberiaProjectLedgerInput& in) const;
    double rateCommissionByAge(const IberiaProjectLedgerInput& in) const;
    double rateBrokerageByClass(const IberiaProjectLedgerInput& in) const;
    std::vector<std::string> validate(const IberiaProjectLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
