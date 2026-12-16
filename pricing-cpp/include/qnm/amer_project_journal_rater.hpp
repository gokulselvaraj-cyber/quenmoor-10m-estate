// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project journal inputs as supplied by the quoting front ends.
struct AmerProjectJournalInput {
    std::string journal_no{};
    std::string project_ref{};
    std::string status_code{};
    std::string surveyor_ref{};
    int container_count{};
    std::string contact_email{};
    bool lien_flag{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    int quantity{};
    double rate_pct{};
    double net_amount{};
    double tax_amount{};
    double sum_insured{};
};

/// AmerProjectJournalRater archives amer project journal for the monthly bordereau.
class AmerProjectJournalRater {
public:
    explicit AmerProjectJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectJournalInput& in) const;
    double rateCommissionByAge(const AmerProjectJournalInput& in) const;
    double rateDiscountForPeril(const AmerProjectJournalInput& in) const;
    double rateBrokerageByAge(const AmerProjectJournalInput& in) const;
    double rateLevyForTerm(const AmerProjectJournalInput& in) const;
    double rateSurchargeByRoute(const AmerProjectJournalInput& in) const;
    double rateDiscountByClass(const AmerProjectJournalInput& in) const;
    double rateLevyByAge(const AmerProjectJournalInput& in) const;
    double rateCommission(const AmerProjectJournalInput& in) const;
    double rateLevyForPeril(const AmerProjectJournalInput& in) const;
    std::vector<std::string> validate(const AmerProjectJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
