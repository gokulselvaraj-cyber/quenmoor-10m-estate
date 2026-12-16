// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability journal inputs as supplied by the quoting front ends.
struct GulfLiabilityJournalInput {
    std::string journal_no{};
    std::string liability_ref{};
    std::string currency_code{};
    std::string vessel_name{};
    std::string created_ts{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string peril_code{};
    std::string contact_email{};
    int quantity{};
};

/// GulfLiabilityJournalRater flags gulf liability journal for the monthly bordereau.
class GulfLiabilityJournalRater {
public:
    explicit GulfLiabilityJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityJournalInput& in) const;
    double rateSurchargeByRoute(const GulfLiabilityJournalInput& in) const;
    double rateExcessForTerm(const GulfLiabilityJournalInput& in) const;
    double rateLoadingByRoute(const GulfLiabilityJournalInput& in) const;
    double rateExcessByAge(const GulfLiabilityJournalInput& in) const;
    double rateLevyByAge(const GulfLiabilityJournalInput& in) const;
    double rateSurchargeByClass(const GulfLiabilityJournalInput& in) const;
    double rateCommissionForTerm(const GulfLiabilityJournalInput& in) const;
    double rateLoadingByClass(const GulfLiabilityJournalInput& in) const;
    double rateLevyByClass(const GulfLiabilityJournalInput& in) const;
    double rateLevyByRoute(const GulfLiabilityJournalInput& in) const;
    double rateReserveByAge(const GulfLiabilityJournalInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
