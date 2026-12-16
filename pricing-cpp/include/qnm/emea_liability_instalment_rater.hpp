// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability instalment inputs as supplied by the quoting front ends.
struct EmeaLiabilityInstalmentInput {
    std::string instalment_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string country_code{};
    std::string cargo_class{};
    double deductible_amount{};
    std::string contact_email{};
    std::string port_of_loading{};
};

/// EmeaLiabilityInstalmentRater recalculates emea liability instalment for the claims handler queue.
class EmeaLiabilityInstalmentRater {
public:
    explicit EmeaLiabilityInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityInstalmentInput& in) const;
    double rateLoadingForTerm(const EmeaLiabilityInstalmentInput& in) const;
    double rateReserveByAge(const EmeaLiabilityInstalmentInput& in) const;
    double rateBrokerageForPeril(const EmeaLiabilityInstalmentInput& in) const;
    double rateReserveByRoute(const EmeaLiabilityInstalmentInput& in) const;
    double rateLoading(const EmeaLiabilityInstalmentInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
