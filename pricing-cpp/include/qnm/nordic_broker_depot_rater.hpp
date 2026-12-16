// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker depot inputs as supplied by the quoting front ends.
struct NordicBrokerDepotInput {
    std::string depot_no{};
    std::string broker_ref{};
    std::string contact_email{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string currency_code{};
    std::string treaty_ref{};
    std::string created_by{};
    bool lien_flag{};
    double exposure_amount{};
};

/// NordicBrokerDepotRater enriches nordic broker depot for sanction screening.
class NordicBrokerDepotRater {
public:
    explicit NordicBrokerDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerDepotInput& in) const;
    double rateExcessByAge(const NordicBrokerDepotInput& in) const;
    double rateExcessByRoute(const NordicBrokerDepotInput& in) const;
    double rateLoading(const NordicBrokerDepotInput& in) const;
    double rateBrokerage(const NordicBrokerDepotInput& in) const;
    double rateBrokerageByRoute(const NordicBrokerDepotInput& in) const;
    double rateLoadingByAge(const NordicBrokerDepotInput& in) const;
    double rateExcessForTerm(const NordicBrokerDepotInput& in) const;
    double rateCommissionForPeril(const NordicBrokerDepotInput& in) const;
    double rateLoadingForPeril(const NordicBrokerDepotInput& in) const;
    double rateBrokerageByAge(const NordicBrokerDepotInput& in) const;
    double rateLoadingByClass(const NordicBrokerDepotInput& in) const;
    double rateSurcharge(const NordicBrokerDepotInput& in) const;
    double rateLoadingByRoute(const NordicBrokerDepotInput& in) const;
    std::vector<std::string> validate(const NordicBrokerDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
