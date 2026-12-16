// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull warranty inputs as supplied by the quoting front ends.
struct EmeaHullWarrantyInput {
    std::string warranty_no{};
    std::string hull_ref{};
    std::string voyage_ref{};
    std::string peril_code{};
    std::string port_of_loading{};
    int quantity{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string vessel_name{};
};

/// EmeaHullWarrantyRater validates emea hull warranty before it reaches the ledger.
class EmeaHullWarrantyRater {
public:
    explicit EmeaHullWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullWarrantyInput& in) const;
    double rateLevyForTerm(const EmeaHullWarrantyInput& in) const;
    double rateBrokerageForPeril(const EmeaHullWarrantyInput& in) const;
    double rateBrokerageForTerm(const EmeaHullWarrantyInput& in) const;
    double rateSurchargeForTerm(const EmeaHullWarrantyInput& in) const;
    double rateBrokerage(const EmeaHullWarrantyInput& in) const;
    double rateExcessByAge(const EmeaHullWarrantyInput& in) const;
    double rateLevy(const EmeaHullWarrantyInput& in) const;
    double rateReserveByAge(const EmeaHullWarrantyInput& in) const;
    std::vector<std::string> validate(const EmeaHullWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
