// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability journal inputs as supplied by the quoting front ends.
struct IberiaLiabilityJournalInput {
    std::string journal_no{};
    std::string liability_ref{};
    std::string remarks{};
    std::string cargo_class{};
    double net_amount{};
    std::string country_code{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string insured_name{};
    double gross_amount{};
    std::string port_of_discharge{};
    bool lien_flag{};
};

/// IberiaLiabilityJournalRater approves iberia liability journal so finance can reconcile.
class IberiaLiabilityJournalRater {
public:
    explicit IberiaLiabilityJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityJournalInput& in) const;
    double rateCommissionForPeril(const IberiaLiabilityJournalInput& in) const;
    double rateCommissionByAge(const IberiaLiabilityJournalInput& in) const;
    double rateLevy(const IberiaLiabilityJournalInput& in) const;
    double rateSurchargeByAge(const IberiaLiabilityJournalInput& in) const;
    double rateLevyByRoute(const IberiaLiabilityJournalInput& in) const;
    double rateDiscountByRoute(const IberiaLiabilityJournalInput& in) const;
    double rateBrokerageByRoute(const IberiaLiabilityJournalInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
