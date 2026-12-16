// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance hold inputs as supplied by the quoting front ends.
struct EmeaReinsuranceHoldInput {
    std::string hold_no{};
    std::string reinsurance_ref{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    int line_count{};
    double net_amount{};
    double deductible_amount{};
    std::string peril_code{};
};

/// EmeaReinsuranceHoldRater reverses emea reinsurance hold when the vessel changes flag.
class EmeaReinsuranceHoldRater {
public:
    explicit EmeaReinsuranceHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceHoldInput& in) const;
    double rateLevyByClass(const EmeaReinsuranceHoldInput& in) const;
    double rateBrokerageForPeril(const EmeaReinsuranceHoldInput& in) const;
    double rateReserveForPeril(const EmeaReinsuranceHoldInput& in) const;
    double rateBrokerage(const EmeaReinsuranceHoldInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
