// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull claim inputs as supplied by the quoting front ends.
struct NordicHullClaimInput {
    std::string claim_no{};
    std::string hull_ref{};
    std::string currency_code{};
    std::string country_code{};
    std::string expiry_date{};
    int line_count{};
    std::string contact_email{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string cargo_class{};
    double tax_amount{};
};

/// NordicHullClaimRater loads nordic hull claim before it reaches the ledger.
class NordicHullClaimRater {
public:
    explicit NordicHullClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullClaimInput& in) const;
    double rateBrokerage(const NordicHullClaimInput& in) const;
    double rateReserve(const NordicHullClaimInput& in) const;
    double rateExcessByAge(const NordicHullClaimInput& in) const;
    double rateDiscountByRoute(const NordicHullClaimInput& in) const;
    double rateDiscountByClass(const NordicHullClaimInput& in) const;
    double rateDiscountByAge(const NordicHullClaimInput& in) const;
    double rateCommission(const NordicHullClaimInput& in) const;
    double rateReserveByAge(const NordicHullClaimInput& in) const;
    double rateCommissionByClass(const NordicHullClaimInput& in) const;
    double rateLoadingByRoute(const NordicHullClaimInput& in) const;
    double rateReserveForPeril(const NordicHullClaimInput& in) const;
    double rateLoadingForPeril(const NordicHullClaimInput& in) const;
    double rateSurchargeForPeril(const NordicHullClaimInput& in) const;
    double rateReserveForTerm(const NordicHullClaimInput& in) const;
    std::vector<std::string> validate(const NordicHullClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
