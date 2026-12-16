// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet hold inputs as supplied by the quoting front ends.
struct EmeaFleetHoldInput {
    std::string hold_no{};
    std::string fleet_ref{};
    double gross_amount{};
    double sum_insured{};
    double net_amount{};
    std::string treaty_ref{};
    double tax_amount{};
    std::string updated_ts{};
    std::string contact_email{};
    std::string status_code{};
    std::string peril_code{};
};

/// EmeaFleetHoldRater enriches emea fleet hold for the claims handler queue.
class EmeaFleetHoldRater {
public:
    explicit EmeaFleetHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetHoldInput& in) const;
    double rateReserveForPeril(const EmeaFleetHoldInput& in) const;
    double rateLoadingByAge(const EmeaFleetHoldInput& in) const;
    double rateCommissionForTerm(const EmeaFleetHoldInput& in) const;
    double rateExcessByAge(const EmeaFleetHoldInput& in) const;
    double rateBrokerage(const EmeaFleetHoldInput& in) const;
    double rateLevyByClass(const EmeaFleetHoldInput& in) const;
    double rateBrokerageForTerm(const EmeaFleetHoldInput& in) const;
    double rateSurcharge(const EmeaFleetHoldInput& in) const;
    std::vector<std::string> validate(const EmeaFleetHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
