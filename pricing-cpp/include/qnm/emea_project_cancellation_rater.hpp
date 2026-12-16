// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project cancellation inputs as supplied by the quoting front ends.
struct EmeaProjectCancellationInput {
    std::string cancellation_no{};
    std::string project_ref{};
    std::string cargo_class{};
    bool lien_flag{};
    std::string created_by{};
    bool approved_flag{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string country_code{};
};

/// EmeaProjectCancellationRater flags emea project cancellation when the vessel changes flag.
class EmeaProjectCancellationRater {
public:
    explicit EmeaProjectCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectCancellationInput& in) const;
    double rateBrokerageForPeril(const EmeaProjectCancellationInput& in) const;
    double rateReserveByAge(const EmeaProjectCancellationInput& in) const;
    double rateCommissionByClass(const EmeaProjectCancellationInput& in) const;
    double rateBrokerageByClass(const EmeaProjectCancellationInput& in) const;
    double rateSurchargeForTerm(const EmeaProjectCancellationInput& in) const;
    double rateSurchargeByAge(const EmeaProjectCancellationInput& in) const;
    double rateCommissionForTerm(const EmeaProjectCancellationInput& in) const;
    double rateDiscount(const EmeaProjectCancellationInput& in) const;
    double rateBrokerageByAge(const EmeaProjectCancellationInput& in) const;
    double rateCommissionByAge(const EmeaProjectCancellationInput& in) const;
    double rateLoadingForPeril(const EmeaProjectCancellationInput& in) const;
    double rateLevyForTerm(const EmeaProjectCancellationInput& in) const;
    std::vector<std::string> validate(const EmeaProjectCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
