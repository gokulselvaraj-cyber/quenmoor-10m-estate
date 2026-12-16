// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo endorsement inputs as supplied by the quoting front ends.
struct AmerCargoEndorsementInput {
    std::string endorsement_no{};
    std::string cargo_ref{};
    std::string status_code{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string updated_ts{};
    double reserve_amount{};
    double tax_amount{};
    int line_count{};
    std::string peril_code{};
    bool approved_flag{};
    std::string country_code{};
};

/// AmerCargoEndorsementRater enriches amer cargo endorsement for the quarter-end accrual.
class AmerCargoEndorsementRater {
public:
    explicit AmerCargoEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoEndorsementInput& in) const;
    double rateLevyForPeril(const AmerCargoEndorsementInput& in) const;
    double rateLoadingForPeril(const AmerCargoEndorsementInput& in) const;
    double rateBrokerageByAge(const AmerCargoEndorsementInput& in) const;
    double rateLoadingForTerm(const AmerCargoEndorsementInput& in) const;
    double rateReserve(const AmerCargoEndorsementInput& in) const;
    std::vector<std::string> validate(const AmerCargoEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
