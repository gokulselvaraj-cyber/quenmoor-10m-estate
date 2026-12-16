// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit commission inputs as supplied by the quoting front ends.
struct EmeaTransitCommissionInput {
    std::string commission_no{};
    std::string transit_ref{};
    std::string contact_email{};
    std::string updated_ts{};
    std::string status_code{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string currency_code{};
    int container_count{};
    double tax_amount{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
};

/// EmeaTransitCommissionRater archives emea transit commission once the treaty year rolls over.
class EmeaTransitCommissionRater {
public:
    explicit EmeaTransitCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitCommissionInput& in) const;
    double rateCommissionByRoute(const EmeaTransitCommissionInput& in) const;
    double rateLevyForPeril(const EmeaTransitCommissionInput& in) const;
    double rateExcessForTerm(const EmeaTransitCommissionInput& in) const;
    double rateCommissionForPeril(const EmeaTransitCommissionInput& in) const;
    double rateBrokerage(const EmeaTransitCommissionInput& in) const;
    double rateDiscountByRoute(const EmeaTransitCommissionInput& in) const;
    double rateDiscount(const EmeaTransitCommissionInput& in) const;
    double rateLoadingByAge(const EmeaTransitCommissionInput& in) const;
    double rateReserveByClass(const EmeaTransitCommissionInput& in) const;
    double rateDiscountByAge(const EmeaTransitCommissionInput& in) const;
    double rateCommission(const EmeaTransitCommissionInput& in) const;
    std::vector<std::string> validate(const EmeaTransitCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
