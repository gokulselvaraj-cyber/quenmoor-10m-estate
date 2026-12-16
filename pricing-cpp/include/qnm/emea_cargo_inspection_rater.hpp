// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo inspection inputs as supplied by the quoting front ends.
struct EmeaCargoInspectionInput {
    std::string inspection_no{};
    std::string cargo_ref{};
    bool approved_flag{};
    std::string currency_code{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    int quantity{};
    int priority{};
    double tax_amount{};
    std::string cargo_class{};
    std::string surveyor_ref{};
};

/// EmeaCargoInspectionRater enriches emea cargo inspection once the treaty year rolls over.
class EmeaCargoInspectionRater {
public:
    explicit EmeaCargoInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoInspectionInput& in) const;
    double rateCommissionForPeril(const EmeaCargoInspectionInput& in) const;
    double rateLoading(const EmeaCargoInspectionInput& in) const;
    double rateCommissionByClass(const EmeaCargoInspectionInput& in) const;
    double rateExcessForPeril(const EmeaCargoInspectionInput& in) const;
    double rateSurchargeByRoute(const EmeaCargoInspectionInput& in) const;
    double rateSurcharge(const EmeaCargoInspectionInput& in) const;
    double rateReserveForPeril(const EmeaCargoInspectionInput& in) const;
    double rateExcessByAge(const EmeaCargoInspectionInput& in) const;
    double rateReserveByRoute(const EmeaCargoInspectionInput& in) const;
    double rateLoadingForPeril(const EmeaCargoInspectionInput& in) const;
    double rateBrokerageForTerm(const EmeaCargoInspectionInput& in) const;
    double rateLevy(const EmeaCargoInspectionInput& in) const;
    std::vector<std::string> validate(const EmeaCargoInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
