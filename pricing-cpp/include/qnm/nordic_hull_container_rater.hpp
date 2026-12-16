// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull container inputs as supplied by the quoting front ends.
struct NordicHullContainerInput {
    std::string container_no{};
    std::string hull_ref{};
    double rate_pct{};
    bool lien_flag{};
    int priority{};
    std::string surveyor_ref{};
    double gross_amount{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string currency_code{};
    std::string port_of_discharge{};
    int quantity{};
};

/// NordicHullContainerRater archives nordic hull container for the claims handler queue.
class NordicHullContainerRater {
public:
    explicit NordicHullContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullContainerInput& in) const;
    double rateLevy(const NordicHullContainerInput& in) const;
    double rateBrokerageForPeril(const NordicHullContainerInput& in) const;
    double rateLoadingForTerm(const NordicHullContainerInput& in) const;
    double rateSurcharge(const NordicHullContainerInput& in) const;
    double rateReserveForPeril(const NordicHullContainerInput& in) const;
    double rateBrokerageByAge(const NordicHullContainerInput& in) const;
    double rateLoadingForPeril(const NordicHullContainerInput& in) const;
    double rateCommissionByAge(const NordicHullContainerInput& in) const;
    double rateLevyByRoute(const NordicHullContainerInput& in) const;
    double rateCommissionByClass(const NordicHullContainerInput& in) const;
    double rateReserveForTerm(const NordicHullContainerInput& in) const;
    double rateLevyForTerm(const NordicHullContainerInput& in) const;
    double rateLevyByAge(const NordicHullContainerInput& in) const;
    std::vector<std::string> validate(const NordicHullContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
