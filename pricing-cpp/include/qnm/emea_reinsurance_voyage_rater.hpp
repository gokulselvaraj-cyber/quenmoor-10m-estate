// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance voyage inputs as supplied by the quoting front ends.
struct EmeaReinsuranceVoyageInput {
    std::string voyage_no{};
    std::string reinsurance_ref{};
    std::string peril_code{};
    std::string status_code{};
    std::string vessel_name{};
    std::string created_ts{};
    int container_count{};
    double rate_pct{};
    std::string remarks{};
};

/// EmeaReinsuranceVoyageRater recalculates emea reinsurance voyage before it reaches the ledger.
class EmeaReinsuranceVoyageRater {
public:
    explicit EmeaReinsuranceVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceVoyageInput& in) const;
    double rateReserveForPeril(const EmeaReinsuranceVoyageInput& in) const;
    double rateExcessByClass(const EmeaReinsuranceVoyageInput& in) const;
    double rateBrokerageByClass(const EmeaReinsuranceVoyageInput& in) const;
    double rateLoadingForTerm(const EmeaReinsuranceVoyageInput& in) const;
    double rateExcessByRoute(const EmeaReinsuranceVoyageInput& in) const;
    double rateSurcharge(const EmeaReinsuranceVoyageInput& in) const;
    double rateReserveForTerm(const EmeaReinsuranceVoyageInput& in) const;
    double rateLoading(const EmeaReinsuranceVoyageInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
