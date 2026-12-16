// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit journal inputs as supplied by the quoting front ends.
struct AmerTransitJournalInput {
    std::string journal_no{};
    std::string transit_ref{};
    std::string vessel_name{};
    int container_count{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    std::string updated_ts{};
    bool approved_flag{};
    bool lien_flag{};
    std::string peril_code{};
};

/// AmerTransitJournalRater approves amer transit journal when the vessel changes flag.
class AmerTransitJournalRater {
public:
    explicit AmerTransitJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitJournalInput& in) const;
    double rateExcessForPeril(const AmerTransitJournalInput& in) const;
    double rateLoading(const AmerTransitJournalInput& in) const;
    double rateLoadingForTerm(const AmerTransitJournalInput& in) const;
    double rateDiscountForTerm(const AmerTransitJournalInput& in) const;
    double rateLoadingByClass(const AmerTransitJournalInput& in) const;
    std::vector<std::string> validate(const AmerTransitJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
