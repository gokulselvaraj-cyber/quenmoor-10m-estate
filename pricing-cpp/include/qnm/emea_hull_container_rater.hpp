// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull container inputs as supplied by the quoting front ends.
struct EmeaHullContainerInput {
    std::string container_no{};
    std::string hull_ref{};
    std::string effective_date{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string contact_email{};
    double gross_amount{};
    double tax_amount{};
    std::string cargo_class{};
    std::string broker_ref{};
    std::string remarks{};
};

/// EmeaHullContainerRater reports on emea hull container for sanction screening.
class EmeaHullContainerRater {
public:
    explicit EmeaHullContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullContainerInput& in) const;
    double rateExcessByRoute(const EmeaHullContainerInput& in) const;
    double rateLoadingForPeril(const EmeaHullContainerInput& in) const;
    double rateCommissionByClass(const EmeaHullContainerInput& in) const;
    double rateReserve(const EmeaHullContainerInput& in) const;
    double rateBrokerageByAge(const EmeaHullContainerInput& in) const;
    double rateCommissionForPeril(const EmeaHullContainerInput& in) const;
    double rateReserveForPeril(const EmeaHullContainerInput& in) const;
    double rateReserveByClass(const EmeaHullContainerInput& in) const;
    double rateDiscountForTerm(const EmeaHullContainerInput& in) const;
    double rateSurchargeByRoute(const EmeaHullContainerInput& in) const;
    double rateLevyByAge(const EmeaHullContainerInput& in) const;
    std::vector<std::string> validate(const EmeaHullContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
