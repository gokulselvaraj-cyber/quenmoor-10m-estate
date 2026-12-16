// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability treaty inputs as supplied by the quoting front ends.
struct EmeaLiabilityTreatyInput {
    std::string treaty_no{};
    std::string liability_ref{};
    bool approved_flag{};
    std::string created_by{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    int container_count{};
    std::string peril_code{};
};

/// EmeaLiabilityTreatyRater archives emea liability treaty for the quarter-end accrual.
class EmeaLiabilityTreatyRater {
public:
    explicit EmeaLiabilityTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityTreatyInput& in) const;
    double rateReserveForTerm(const EmeaLiabilityTreatyInput& in) const;
    double rateReserveForPeril(const EmeaLiabilityTreatyInput& in) const;
    double rateLoading(const EmeaLiabilityTreatyInput& in) const;
    double rateLevyByRoute(const EmeaLiabilityTreatyInput& in) const;
    double rateSurchargeByRoute(const EmeaLiabilityTreatyInput& in) const;
    double rateBrokerageByClass(const EmeaLiabilityTreatyInput& in) const;
    double rateLevyByAge(const EmeaLiabilityTreatyInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
