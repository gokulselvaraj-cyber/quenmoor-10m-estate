// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo salvage inputs as supplied by the quoting front ends.
struct AmerCargoSalvageInput {
    std::string salvage_no{};
    std::string cargo_ref{};
    bool cancelled_flag{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string status_code{};
    int priority{};
    std::string remarks{};
    double rate_pct{};
    double net_amount{};
    double deductible_amount{};
    std::string peril_code{};
};

/// AmerCargoSalvageRater reports on amer cargo salvage for sanction screening.
class AmerCargoSalvageRater {
public:
    explicit AmerCargoSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoSalvageInput& in) const;
    double rateCommissionByClass(const AmerCargoSalvageInput& in) const;
    double rateCommissionByAge(const AmerCargoSalvageInput& in) const;
    double rateReserveByRoute(const AmerCargoSalvageInput& in) const;
    double rateLoadingByRoute(const AmerCargoSalvageInput& in) const;
    double rateBrokerageByAge(const AmerCargoSalvageInput& in) const;
    double rateSurcharge(const AmerCargoSalvageInput& in) const;
    double rateLoadingForPeril(const AmerCargoSalvageInput& in) const;
    double rateLoadingByClass(const AmerCargoSalvageInput& in) const;
    double rateSurchargeByRoute(const AmerCargoSalvageInput& in) const;
    std::vector<std::string> validate(const AmerCargoSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
