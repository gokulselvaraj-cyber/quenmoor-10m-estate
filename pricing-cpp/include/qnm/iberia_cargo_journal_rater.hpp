// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo journal inputs as supplied by the quoting front ends.
struct IberiaCargoJournalInput {
    std::string journal_no{};
    std::string cargo_ref{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    int quantity{};
    bool approved_flag{};
    double gross_amount{};
    double rate_pct{};
    int priority{};
    std::string vessel_name{};
    int container_count{};
    std::string treaty_ref{};
    std::string insured_name{};
};

/// IberiaCargoJournalRater re-rates iberia cargo journal once the treaty year rolls over.
class IberiaCargoJournalRater {
public:
    explicit IberiaCargoJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoJournalInput& in) const;
    double rateLevyByAge(const IberiaCargoJournalInput& in) const;
    double rateReserveByAge(const IberiaCargoJournalInput& in) const;
    double rateLoadingByClass(const IberiaCargoJournalInput& in) const;
    double rateLevyByClass(const IberiaCargoJournalInput& in) const;
    double rateCommission(const IberiaCargoJournalInput& in) const;
    double rateLoadingForPeril(const IberiaCargoJournalInput& in) const;
    double rateLevy(const IberiaCargoJournalInput& in) const;
    double rateReserveByClass(const IberiaCargoJournalInput& in) const;
    double rateReserveByRoute(const IberiaCargoJournalInput& in) const;
    double rateDiscountByRoute(const IberiaCargoJournalInput& in) const;
    std::vector<std::string> validate(const IberiaCargoJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
