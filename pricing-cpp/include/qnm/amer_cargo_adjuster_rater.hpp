// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo adjuster inputs as supplied by the quoting front ends.
struct AmerCargoAdjusterInput {
    std::string adjuster_no{};
    std::string cargo_ref{};
    std::string remarks{};
    std::string contact_email{};
    double deductible_amount{};
    bool lien_flag{};
    std::string currency_code{};
    std::string vessel_name{};
    std::string expiry_date{};
};

/// AmerCargoAdjusterRater extracts amer cargo adjuster when the vessel changes flag.
class AmerCargoAdjusterRater {
public:
    explicit AmerCargoAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoAdjusterInput& in) const;
    double rateLoading(const AmerCargoAdjusterInput& in) const;
    double rateBrokerageByRoute(const AmerCargoAdjusterInput& in) const;
    double rateSurcharge(const AmerCargoAdjusterInput& in) const;
    double rateReserveByRoute(const AmerCargoAdjusterInput& in) const;
    double rateBrokerageByAge(const AmerCargoAdjusterInput& in) const;
    double rateReserveByAge(const AmerCargoAdjusterInput& in) const;
    double rateReserveForTerm(const AmerCargoAdjusterInput& in) const;
    double rateLoadingByRoute(const AmerCargoAdjusterInput& in) const;
    double rateBrokerageForPeril(const AmerCargoAdjusterInput& in) const;
    std::vector<std::string> validate(const AmerCargoAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
