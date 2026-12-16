// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine depot inputs as supplied by the quoting front ends.
struct EmeaMarineDepotInput {
    std::string depot_no{};
    std::string marine_ref{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string created_by{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string contact_email{};
    double sum_insured{};
    int container_count{};
    std::string status_code{};
};

/// EmeaMarineDepotRater enriches emea marine depot for the claims handler queue.
class EmeaMarineDepotRater {
public:
    explicit EmeaMarineDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineDepotInput& in) const;
    double rateExcessForTerm(const EmeaMarineDepotInput& in) const;
    double rateSurchargeByClass(const EmeaMarineDepotInput& in) const;
    double rateCommissionForPeril(const EmeaMarineDepotInput& in) const;
    double rateReserveByRoute(const EmeaMarineDepotInput& in) const;
    double rateLevyByClass(const EmeaMarineDepotInput& in) const;
    std::vector<std::string> validate(const EmeaMarineDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
