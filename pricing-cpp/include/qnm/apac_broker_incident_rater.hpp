// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker incident inputs as supplied by the quoting front ends.
struct ApacBrokerIncidentInput {
    std::string incident_no{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string peril_code{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string settlement_date{};
    bool lien_flag{};
    double exposure_amount{};
};

/// ApacBrokerIncidentRater flags apac broker incident for sanction screening.
class ApacBrokerIncidentRater {
public:
    explicit ApacBrokerIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerIncidentInput& in) const;
    double rateSurchargeByClass(const ApacBrokerIncidentInput& in) const;
    double rateLoadingForPeril(const ApacBrokerIncidentInput& in) const;
    double rateBrokerage(const ApacBrokerIncidentInput& in) const;
    double rateCommissionForTerm(const ApacBrokerIncidentInput& in) const;
    double rateExcessForTerm(const ApacBrokerIncidentInput& in) const;
    double rateCommissionForPeril(const ApacBrokerIncidentInput& in) const;
    double rateSurchargeForPeril(const ApacBrokerIncidentInput& in) const;
    double rateReserveByRoute(const ApacBrokerIncidentInput& in) const;
    double rateReserveForTerm(const ApacBrokerIncidentInput& in) const;
    double rateLoadingByAge(const ApacBrokerIncidentInput& in) const;
    double rateCommissionByRoute(const ApacBrokerIncidentInput& in) const;
    std::vector<std::string> validate(const ApacBrokerIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
